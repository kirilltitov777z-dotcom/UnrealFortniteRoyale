#include "FortniteArenaGameMode.h"
#include "FortniteFighter.h"
#include "FortniteGameInstance.h"
#include "FortniteCosmetics.h"
#include "FortniteMenuWidget.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AFortniteArenaGameMode::AFortniteArenaGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = nullptr;
}

void AFortniteArenaGameMode::BeginPlay()
{
    Super::BeginPlay();
    StartMatch();
}

void AFortniteArenaGameMode::StartMatch()
{
    Fighters.Empty();
    PlayerFighter = nullptr;
    AliveCount = BotCount + 1;
    MatchTime = 0.f;
    RingRadius = 1200.f;
    bMatchOver = false;

    UFortniteGameInstance* GI = Cast<UFortniteGameInstance>(GetGameInstance());
    const FFortniteCosmetic PlayerSkin = GI != nullptr ? UFortniteCosmetics::Find(UFortniteCosmetics::Skins(), GI->GetEquippedSkin()) : UFortniteCosmetics::Skins()[0];
    const FFortniteCosmetic PlayerSword = GI != nullptr ? UFortniteCosmetics::Find(UFortniteCosmetics::Swords(), GI->GetEquippedSword()) : UFortniteCosmetics::Swords()[0];

    const int32 Total = BotCount + 1;
    for (int32 i = 0; i < Total; ++i)
    {
        const float Angle = 2.f * PI * static_cast<float>(i) / static_cast<float>(Total);
        const FVector Position(FMath::Cos(Angle) * 900.f, FMath::Sin(Angle) * 900.f, 90.f);
        AFortniteFighter* Fighter = GetWorld()->SpawnActor<AFortniteFighter>(AFortniteFighter::StaticClass(), Position, FRotator::ZeroRotator);
        if (Fighter == nullptr)
        {
            continue;
        }

        Fighter->bIsPlayer = (i == 0);
        Fighter->FighterName = Fighter->bIsPlayer ? TEXT("you") : FString::Printf(TEXT("bot_%d"), i);
        Fighter->WeaponDamage = Fighter->bIsPlayer ? 18 : 10;
        Fighter->Shield = 50.f;

        if (Fighter->bIsPlayer)
        {
            Fighter->ApplyCosmetics(PlayerSkin, PlayerSword);
            PlayerFighter = Fighter;
        }
        else
        {
            const TArray<FFortniteCosmetic>& Skins = UFortniteCosmetics::Skins();
            const TArray<FFortniteCosmetic>& Swords = UFortniteCosmetics::Swords();
            Fighter->ApplyCosmetics(Skins[FMath::RandRange(0, Skins.Num() - 1)], Swords[FMath::RandRange(0, Swords.Num() - 1)]);
        }

        Fighters.Add(Fighter);
    }
}

void AFortniteArenaGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (bMatchOver || Fighters.Num() == 0)
    {
        return;
    }

    MatchTime += DeltaSeconds;

    if (MatchTime > ShrinkStart)
    {
        const float T = FMath::Clamp((MatchTime - ShrinkStart) / ShrinkDuration, 0.f, 1.f);
        RingRadius = FMath::Lerp(1200.f, 120.f, T);
    }

    MovePlayer(DeltaSeconds);
    MoveBots(DeltaSeconds);
    CheckEliminations();

    if (!bMatchOver && AliveCount <= 1)
    {
        for (AFortniteFighter* Fighter : Fighters)
        {
            if (Fighter != nullptr && Fighter->bAlive)
            {
                Fighter->Place = 1;
                if (Fighter->bIsPlayer)
                {
                    FinishMatch(1);
                }
                break;
            }
        }
    }
}

void AFortniteArenaGameMode::MovePlayer(float DeltaSeconds)
{
    if (PlayerFighter == nullptr || !PlayerFighter->bAlive)
    {
        return;
    }

    APlayerController* Controller = UGameplayStatics::GetPlayerController(this, 0);
    if (Controller == nullptr)
    {
        return;
    }

    const float X = Controller->GetInputAxisValue(TEXT("MoveX"));
    const float Y = Controller->GetInputAxisValue(TEXT("MoveY"));
    const FVector Direction(X, Y, 0.f);
    if (!Direction.IsNearlyZero())
    {
        PlayerFighter->AddActorWorldOffset(Direction.GetSafeNormal() * 260.f * DeltaSeconds);
    }
}

void AFortniteArenaGameMode::MoveBots(float DeltaSeconds)
{
    for (AFortniteFighter* Bot : Fighters)
    {
        if (Bot == nullptr || Bot->bIsPlayer || !Bot->bAlive)
        {
            continue;
        }

        FVector ToCenter = FVector::ZeroVector - Bot->GetActorLocation();
        ToCenter.Z = 0.f;
        if (!ToCenter.IsNearlyZero())
        {
            const FVector Wobble(FMath::Sin(MatchTime + Bot->GetUniqueID()), FMath::Cos(MatchTime + Bot->GetUniqueID()), 0.f);
            const FVector Step = (ToCenter.GetSafeNormal() + Wobble * 0.25f).GetSafeNormal();
            Bot->AddActorWorldOffset(Step * 130.f * DeltaSeconds);
        }

        if (Bot->AttackCooldown <= 0.f)
        {
            AFortniteFighter* Target = nullptr;
            float BestDistance = 520.f;
            for (AFortniteFighter* Other : Fighters)
            {
                if (Other == nullptr || Other == Bot || !Other->bAlive)
                {
                    continue;
                }
                const float Distance = FVector::Dist2D(Bot->GetActorLocation(), Other->GetActorLocation());
                if (Distance < BestDistance)
                {
                    BestDistance = Distance;
                    Target = Other;
                }
            }

            if (Target != nullptr)
            {
                Target->TakeDamage(static_cast<float>(Bot->WeaponDamage));
                Bot->AttackCooldown = 1.1f;
            }
        }
    }
}

void AFortniteArenaGameMode::CheckEliminations()
{
    for (AFortniteFighter* Fighter : Fighters)
    {
        if (Fighter == nullptr || Fighter->bAlive || Fighter->Place > 0)
        {
            continue;
        }

        Fighter->Place = AliveCount + 1;
        AliveCount = FMath::Max(0, AliveCount - 1);

        const float Distance = FVector::Dist2D(Fighter->GetActorLocation(), FVector::ZeroVector);
        if (Distance <= RingRadius)
        {
            // eliminated in a fight
        }

        if (Fighter->bIsPlayer)
        {
            FinishMatch(Fighter->Place);
            return;
        }
    }

    for (AFortniteFighter* Fighter : Fighters)
    {
        if (Fighter != nullptr && Fighter->bAlive)
        {
            const float Distance = FVector::Dist2D(Fighter->GetActorLocation(), FVector::ZeroVector);
            if (Distance > RingRadius)
            {
                Fighter->TakeDamage(8.f * GetWorld()->GetDeltaSeconds());
            }
        }
    }
}

void AFortniteArenaGameMode::FinishMatch(int32 Place)
{
    if (bMatchOver)
    {
        return;
    }
    bMatchOver = true;

    UFortniteGameInstance* GI = Cast<UFortniteGameInstance>(GetGameInstance());
    const int32 Reward = GI != nullptr ? GI->AwardMatch(Place, BotCount + 1) : 0;

    APlayerController* Controller = UGameplayStatics::GetPlayerController(this, 0);
    if (Controller == nullptr)
    {
        return;
    }

    UFortniteMenuWidget* Result = CreateWidget<UFortniteMenuWidget>(Controller, UFortniteMenuWidget::StaticClass());
    if (Result != nullptr)
    {
        Result->AddToViewport(100);
        Result->ShowResult(Place, Reward);
    }

    FInputModeUIOnly InputMode;
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    Controller->SetInputMode(InputMode);
    Controller->bShowMouseCursor = true;
}

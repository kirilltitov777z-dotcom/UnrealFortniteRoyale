#include "FortniteGameInstance.h"
#include "FortniteSaveGame.h"
#include "FortniteCosmetics.h"
#include "FortniteGraphicsSettings.h"
#include "Kismet/GameplayStatics.h"

namespace
{
    const TCHAR* SaveSlot = TEXT("FortniteRoyaleSave");
}

void UFortniteGameInstance::Init()
{
    Super::Init();
    LoadProgress();
}

void UFortniteGameInstance::LoadProgress()
{
    UFortniteSaveGame* Save = Cast<UFortniteSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot, 0));
    if (Save == nullptr)
    {
        Save = Cast<UFortniteSaveGame>(UGameplayStatics::CreateSaveGameObject(UFortniteSaveGame::StaticClass()));
        if (Save != nullptr)
        {
            Save->Eco = 150;
            UGameplayStatics::SaveGameToSlot(Save, SaveSlot, 0);
        }
        return;
    }

    Eco = Save->Eco;
    Matches = Save->Matches;
    Wins = Save->Wins;
    EquippedSkin = Save->EquippedSkin;
    EquippedSword = Save->EquippedSword;
    Owned = Save->Owned;
    QualityLevel = Save->QualityLevel;
    FrameRateLimit = Save->FrameRateLimit;
    Sensitivity = Save->Sensitivity;
    bOutlines = Save->bOutlines;
}

void UFortniteGameInstance::SaveProgress()
{
    UFortniteSaveGame* Save = Cast<UFortniteSaveGame>(UGameplayStatics::CreateSaveGameObject(UFortniteSaveGame::StaticClass()));
    if (Save == nullptr)
    {
        return;
    }

    Save->Eco = Eco;
    Save->Matches = Matches;
    Save->Wins = Wins;
    Save->EquippedSkin = EquippedSkin;
    Save->EquippedSword = EquippedSword;
    Save->Owned = Owned;
    Save->QualityLevel = QualityLevel;
    Save->FrameRateLimit = FrameRateLimit;
    Save->Sensitivity = Sensitivity;
    Save->bOutlines = bOutlines;
    UGameplayStatics::SaveGameToSlot(Save, SaveSlot, 0);
}

bool UFortniteGameInstance::IsOwned(const FString& Id) const
{
    return Owned.Contains(Id) || Id == TEXT("skin_default") || Id == TEXT("sword_steel");
}

bool UFortniteGameInstance::BuyItem(const FString& Id, bool bIsSword)
{
    if (IsOwned(Id))
    {
        return true;
    }

    const TArray<FFortniteCosmetic>& List = bIsSword ? UFortniteCosmetics::Swords() : UFortniteCosmetics::Skins();
    const FFortniteCosmetic Item = UFortniteCosmetics::Find(List, Id);
    if (Eco < Item.Price)
    {
        return false;
    }

    Eco -= Item.Price;
    Owned.Add(Id);
    EquipItem(Id, bIsSword);
    SaveProgress();
    return true;
}

void UFortniteGameInstance::EquipItem(const FString& Id, bool bIsSword)
{
    if (!IsOwned(Id))
    {
        return;
    }

    if (bIsSword)
    {
        EquippedSword = Id;
    }
    else
    {
        EquippedSkin = Id;
    }
    SaveProgress();
}

int32 UFortniteGameInstance::RewardForPlace(int32 Place, int32 TotalPlayers)
{
    if (Place <= 1) return 300;
    if (Place == 2) return 220;
    if (Place == 3) return 160;
    if (Place == 4) return 120;
    if (Place == 5) return 90;
    if (Place <= 10) return 60;
    return 25;
}

int32 UFortniteGameInstance::AwardMatch(int32 Place, int32 TotalPlayers)
{
    const int32 Reward = RewardForPlace(Place, TotalPlayers);
    Eco += Reward;
    Matches++;
    if (Place == 1)
    {
        Wins++;
    }
    SaveProgress();
    return Reward;
}

void UFortniteGameInstance::SetGraphicsSettings(int32 InQuality, int32 InFps, float InSensitivity, bool bInOutlines)
{
    QualityLevel = FMath::Clamp(InQuality, 0, 4);
    FrameRateLimit = FMath::Clamp(InFps, 30, 120);
    Sensitivity = FMath::Clamp(InSensitivity, 0.5f, 2.f);
    bOutlines = bInOutlines;

    UFortniteGraphicsSettings::Apply(QualityLevel, FrameRateLimit, bOutlines);
    SaveProgress();
}

void UFortniteGameInstance::ResetProgress()
{
    Eco = 150;
    Matches = 0;
    Wins = 0;
    Owned.Empty();
    EquippedSkin = TEXT("skin_default");
    EquippedSword = TEXT("sword_steel");
    QualityLevel = 3;
    FrameRateLimit = 60;
    Sensitivity = 1.f;
    bOutlines = true;
    UFortniteGraphicsSettings::Apply(QualityLevel, FrameRateLimit, bOutlines);
    SaveProgress();
}

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FortniteArenaGameMode.generated.h"

class AFortniteFighter;

UCLASS()
class FORTNITEROYALE_API AFortniteArenaGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFortniteArenaGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Match") int32 BotCount = 9;
    UPROPERTY(BlueprintReadOnly, Category="Match") float RingRadius = 1200.f;
    UPROPERTY(BlueprintReadOnly, Category="Match") int32 AliveCount = 0;

    UFUNCTION(BlueprintCallable, Category="Match") void StartMatch();

private:
    UPROPERTY() TArray<AFortniteFighter*> Fighters;
    UPROPERTY() AFortniteFighter* PlayerFighter = nullptr;

    float MatchTime = 0.f;
    float ShrinkStart = 15.f;
    float ShrinkDuration = 110.f;
    bool bMatchOver = false;

    void MoveBots(float DeltaSeconds);
    void MovePlayer(float DeltaSeconds);
    void CheckEliminations();
    void FinishMatch(int32 Place);
};

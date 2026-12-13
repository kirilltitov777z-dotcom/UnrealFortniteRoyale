#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "FortniteSaveGame.generated.h"

UCLASS()
class FORTNITEROYALE_API UFortniteSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY() int32 Eco = 150;
    UPROPERTY() int32 Matches = 0;
    UPROPERTY() int32 Wins = 0;
    UPROPERTY() FString EquippedSkin = TEXT("skin_default");
    UPROPERTY() FString EquippedSword = TEXT("sword_steel");
    UPROPERTY() TArray<FString> Owned;
    UPROPERTY() int32 QualityLevel = 3;
    UPROPERTY() int32 FrameRateLimit = 60;
    UPROPERTY() float Sensitivity = 1.f;
    UPROPERTY() bool bOutlines = true;
};

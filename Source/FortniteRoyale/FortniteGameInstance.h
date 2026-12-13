#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "FortniteGameInstance.generated.h"

UCLASS()
class FORTNITEROYALE_API UFortniteGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    virtual void Init() override;

    UFUNCTION(BlueprintCallable) int32 GetEco() const { return Eco; }
    UFUNCTION(BlueprintCallable) bool BuyItem(const FString& Id, bool bIsSword);
    UFUNCTION(BlueprintCallable) void EquipItem(const FString& Id, bool bIsSword);
    UFUNCTION(BlueprintCallable) bool IsOwned(const FString& Id) const;
    UFUNCTION(BlueprintCallable) int32 AwardMatch(int32 Place, int32 TotalPlayers);
    UFUNCTION(BlueprintCallable) static int32 RewardForPlace(int32 Place, int32 TotalPlayers);

    UFUNCTION(BlueprintCallable) int32 GetQualityLevel() const { return QualityLevel; }
    UFUNCTION(BlueprintCallable) int32 GetFrameRateLimit() const { return FrameRateLimit; }
    UFUNCTION(BlueprintCallable) float GetSensitivity() const { return Sensitivity; }
    UFUNCTION(BlueprintCallable) bool GetOutlines() const { return bOutlines; }
    UFUNCTION(BlueprintCallable) FString GetEquippedSkin() const { return EquippedSkin; }
    UFUNCTION(BlueprintCallable) FString GetEquippedSword() const { return EquippedSword; }
    UFUNCTION(BlueprintCallable) int32 GetMatches() const { return Matches; }
    UFUNCTION(BlueprintCallable) int32 GetWins() const { return Wins; }

    UFUNCTION(BlueprintCallable) void SetGraphicsSettings(int32 InQuality, int32 InFps, float InSensitivity, bool bInOutlines);
    UFUNCTION(BlueprintCallable) void ResetProgress();
    UFUNCTION(BlueprintCallable) void SaveProgress();

private:
    void LoadProgress();

    int32 Eco = 150;
    int32 Matches = 0;
    int32 Wins = 0;
    FString EquippedSkin = TEXT("skin_default");
    FString EquippedSword = TEXT("sword_steel");
    TArray<FString> Owned;

    int32 QualityLevel = 3;
    int32 FrameRateLimit = 60;
    float Sensitivity = 1.f;
    bool bOutlines = true;
};

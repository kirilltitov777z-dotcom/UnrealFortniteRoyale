#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FortniteCosmetics.h"
#include "FortniteFighter.generated.h"

UCLASS()
class FORTNITEROYALE_API AFortniteFighter : public AActor
{
    GENERATED_BODY()

public:
    AFortniteFighter();

    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) UStaticMeshComponent* Body = nullptr;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) UStaticMeshComponent* Sword = nullptr;

    UPROPERTY(BlueprintReadOnly) float Health = 100.f;
    UPROPERTY(BlueprintReadOnly) float Shield = 0.f;
    UPROPERTY(BlueprintReadOnly) bool bIsPlayer = false;
    UPROPERTY(BlueprintReadOnly) bool bAlive = true;
    UPROPERTY(BlueprintReadOnly) int32 Place = 0;
    UPROPERTY(BlueprintReadOnly) FString FighterName;
    UPROPERTY(BlueprintReadOnly) int32 WeaponDamage = 10;
    float AttackCooldown = 0.f;

    UFUNCTION(BlueprintCallable) void ApplyCosmetics(const FFortniteCosmetic& Skin, const FFortniteCosmetic& SwordSkin);
    UFUNCTION(BlueprintCallable) void TakeDamage(float Amount);

private:
    UMaterialInstanceDynamic* BodyMaterial = nullptr;
    UMaterialInstanceDynamic* SwordMaterial = nullptr;
};

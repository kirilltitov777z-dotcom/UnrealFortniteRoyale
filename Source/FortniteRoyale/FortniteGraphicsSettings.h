#pragma once

#include "CoreMinimal.h"
#include "FortniteGraphicsSettings.generated.h"

UCLASS()
class FORTNITEROYALE_API UFortniteGraphicsSettings : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Fortnite|Graphics")
    static void Apply(int32 QualityLevel, int32 FrameRateLimit, bool bOutlines);

    UFUNCTION(BlueprintCallable, Category="Fortnite|Graphics")
    static void ApplyMobilePreset();

    UFUNCTION(BlueprintCallable, Category="Fortnite|Graphics")
    static FString QualityName(int32 QualityLevel);
};

#pragma once

#include "CoreMinimal.h"
#include "FortniteCosmetics.generated.h"

USTRUCT(BlueprintType)
struct FFortniteCosmetic
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) FString Id;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FString Name;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Price = 0;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FLinearColor Primary = FLinearColor::White;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FLinearColor Secondary = FLinearColor::White;
};

UCLASS()
class FORTNITEROYALE_API UFortniteCosmetics : public UObject
{
    GENERATED_BODY()

public:
    static const TArray<FFortniteCosmetic>& Skins();
    static const TArray<FFortniteCosmetic>& Swords();
    static FFortniteCosmetic Find(const TArray<FFortniteCosmetic>& List, const FString& Id);
};

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FortniteMenuWidget.generated.h"

DECLARE_DELEGATE_TwoParams(FOnFortniteShopItemClicked, FString, bool);

UCLASS()
class FORTNITEROYALE_API UFortniteShopButtonProxy : public UObject
{
    GENERATED_BODY()

public:
    FString ItemId;
    bool bIsSword = false;
    FOnFortniteShopItemClicked OnClickedItem;

    UFUNCTION()
    void HandleClick();
};

UCLASS()
class FORTNITEROYALE_API UFortniteMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable) void ShowResult(int32 Place, int32 Reward);
    UFUNCTION(BlueprintCallable) void RefreshMenu();

private:
    UPROPERTY() UCanvasPanel* RootCanvas = nullptr;
    UPROPERTY() UTextBlock* WalletText = nullptr;
    UPROPERTY() UTextBlock* StatusText = nullptr;
    UPROPERTY() UTextBlock* TabTitle = nullptr;
    UPROPERTY() UScrollBox* ItemScroll = nullptr;
    UPROPERTY() UVerticalBox* ItemList = nullptr;
    UPROPERTY() UCanvasPanel* SettingsPanel = nullptr;
    UPROPERTY() UTextBlock* QualityLabel = nullptr;
    UPROPERTY() UTextBlock* FpsLabel = nullptr;
    UPROPERTY() UTextBlock* SensLabel = nullptr;
    UPROPERTY() USlider* QualitySlider = nullptr;
    UPROPERTY() USlider* FpsSlider = nullptr;
    UPROPERTY() USlider* SensSlider = nullptr;
    UPROPERTY() UCheckBox* OutlineCheck = nullptr;
    UPROPERTY() TArray<UFortniteShopButtonProxy*> Proxies;

    int32 CurrentTab = 0;
    int32 PendingQuality = 3;
    int32 PendingFps = 60;
    float PendingSensitivity = 1.f;
    bool bPendingOutlines = true;

    UCanvasPanelSlot* AddAt(UWidget* Widget, FVector2D Position, FVector2D Size);
    UButton* MakeButton(const FString& Text, FVector2D Position, FVector2D Size, const FLinearColor& Color);
    UTextBlock* MakeLabel(const FString& Text, FVector2D Position, FVector2D Size, int32 FontSize, const FLinearColor& Color);
    UImage* MakePanel(FVector2D Position, FVector2D Size, const FLinearColor& Color);
    UFortniteGameInstance* GetFortniteGI() const;

    void BuildShell();
    void RebuildShop();
    void BuildSettingsPanel();

    UFUNCTION() void OnTabSkins();
    UFUNCTION() void OnTabSwords();
    UFUNCTION() void OnTabSettings();
    UFUNCTION() void HandleShopItem(FString Id, bool bIsSword);
    UFUNCTION() void OnQualityChanged(float Value);
    UFUNCTION() void OnFpsChanged(float Value);
    UFUNCTION() void OnSensitivityChanged(float Value);
    UFUNCTION() void OnOutlineChanged(bool bValue);
    UFUNCTION() void ApplySettings();
    UFUNCTION() void ResetSettings();
};

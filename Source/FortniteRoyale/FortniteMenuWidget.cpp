#include "FortniteMenuWidget.h"
#include "FortniteGameInstance.h"
#include "FortniteCosmetics.h"
#include "FortniteGraphicsSettings.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/ScrollBox.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/Slider.h"
#include "Components/CheckBox.h"
#include "Components/Image.h"
#include "Styling/SlateBrush.h"
#include "Styling/SlateTypes.h"

void UFortniteShopButtonProxy::HandleClick()
{
    OnClickedItem.ExecuteIfBound(ItemId, bIsSword);
}

TSharedRef<SWidget> UFortniteMenuWidget::RebuildWidget()
{
    RootCanvas = CreateWidget<UCanvasPanel>(this, UCanvasPanel::StaticClass());
    return RootCanvas->TakeWidget();
}

void UFortniteMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    BuildShell();
    RefreshMenu();
}

UFortniteGameInstance* UFortniteMenuWidget::GetFortniteGI() const
{
    return GetWorld() != nullptr ? Cast<UFortniteGameInstance>(GetWorld()->GetGameInstance()) : nullptr;
}

UCanvasPanelSlot* UFortniteMenuWidget::AddAt(UWidget* Widget, FVector2D Position, FVector2D Size)
{
    UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(Widget);
    Slot->SetPosition(Position);
    Slot->SetSize(Size);
    return Slot;
}

UImage* UFortniteMenuWidget::MakePanel(FVector2D Position, FVector2D Size, const FLinearColor& Color)
{
    UImage* Image = CreateWidget<UImage>(this, UImage::StaticClass());
    FSlateBrush Brush;
    Brush.DrawAs = ESlateBrushDrawType::Box;
    Brush.SetColorAndOpacity(Color);
    Image->SetBrush(Brush);
    AddAt(Image, Position, Size);
    return Image;
}

UTextBlock* UFortniteMenuWidget::MakeLabel(const FString& Text, FVector2D Position, FVector2D Size, int32 FontSize, const FLinearColor& Color)
{
    UTextBlock* Block = CreateWidget<UTextBlock>(this, UTextBlock::StaticClass());
    Block->SetText(FText::FromString(Text));
    Block->SetColorAndOpacity(FSlateColor(Color));
    Block->SetJustification(ETextJustify::Center);
    FSlateFontInfo Font = Block->GetFont();
    Font.Size = FontSize;
    Block->SetFont(Font);
    AddAt(Block, Position, Size);
    return Block;
}

UButton* UFortniteMenuWidget::MakeButton(const FString& Text, FVector2D Position, FVector2D Size, const FLinearColor& Color)
{
    UButton* Button = CreateWidget<UButton>(this, UButton::StaticClass());

    FSlateBrush Brush;
    Brush.DrawAs = ESlateBrushDrawType::Box;
    Brush.SetColorAndOpacity(Color);
    FButtonStyle Style;
    Style.Normal = Brush;
    Style.Hovered = Brush;
    Style.Pressed = Brush;
    Style.Disabled = Brush;
    Button->SetStyle(Style);

    UTextBlock* Label = CreateWidget<UTextBlock>(this, UTextBlock::StaticClass());
    Label->SetText(FText::FromString(Text));
    Label->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Label->SetJustification(ETextJustify::Center);
    FSlateFontInfo Font = Label->GetFont();
    Font.Size = 18;
    Label->SetFont(Font);
    Button->SetContent(Label);

    AddAt(Button, Position, Size);
    return Button;
}

void UFortniteMenuWidget::BuildShell()
{
    const FLinearColor Dark(0.05f, 0.06f, 0.12f, 1.f);
    const FLinearColor Orange(0.95f, 0.30f, 0.12f, 1.f);
    const FLinearColor Blue(0.20f, 0.24f, 0.40f, 1.f);

    MakePanel(FVector2D(0, 0), FVector2D(720, 1280), Dark);
    MakePanel(FVector2D(0, 0), FVector2D(720, 8), Orange);

    MakeLabel(TEXT("eco"), FVector2D(30, 45), FVector2D(660, 70), 54, FLinearColor::White);
    MakeLabel(TEXT("battle royale"), FVector2D(30, 100), FVector2D(660, 30), 16,
        FLinearColor(0.75f, 0.82f, 0.95f));
    WalletText = MakeLabel(TEXT("ЭКО: 0"), FVector2D(30, 120), FVector2D(400, 44), 26, FLinearColor(1.f, 0.9f, 0.25f));
    StatusText = MakeLabel(TEXT(""), FVector2D(30, 166), FVector2D(660, 40), 19, FLinearColor(0.75f, 0.85f, 1.f));

    UButton* SkinTab = MakeButton(TEXT("СКИНЫ"), FVector2D(30, 225), FVector2D(200, 56), Orange);
    UButton* SwordTab = MakeButton(TEXT("МЕЧИ"), FVector2D(245, 225), FVector2D(200, 56), Blue);
    UButton* SettingsTab = MakeButton(TEXT("НАСТРОЙКИ"), FVector2D(460, 225), FVector2D(230, 56), Blue);
    SkinTab->OnClicked.AddDynamic(this, &UFortniteMenuWidget::OnTabSkins);
    SwordTab->OnClicked.AddDynamic(this, &UFortniteMenuWidget::OnTabSwords);
    SettingsTab->OnClicked.AddDynamic(this, &UFortniteMenuWidget::OnTabSettings);

    ItemScroll = CreateWidget<UScrollBox>(this, UScrollBox::StaticClass());
    ItemList = CreateWidget<UVerticalBox>(this, UVerticalBox::StaticClass());
    ItemScroll->AddChild(ItemList);
    AddAt(ItemScroll, FVector2D(30, 305), FVector2D(660, 900));

    SettingsPanel = CreateWidget<UCanvasPanel>(this, UCanvasPanel::StaticClass());
    AddAt(SettingsPanel, FVector2D(30, 305), FVector2D(660, 900));
    SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
    BuildSettingsPanel();
}

void UFortniteMenuWidget::BuildSettingsPanel()
{
    const FLinearColor Blue(0.20f, 0.35f, 0.55f, 1.f);
    const FLinearColor Green(0.15f, 0.62f, 0.35f, 1.f);
    const FLinearColor Red(0.65f, 0.18f, 0.22f, 1.f);

    UCanvasPanel* OldRoot = RootCanvas;
    RootCanvas = SettingsPanel;

    QualityLabel = MakeLabel(TEXT("Качество: ВЫСОКО"), FVector2D(20, 10), FVector2D(360, 40), 22, FLinearColor::White);
    QualitySlider = CreateWidget<USlider>(this, USlider::StaticClass());
    QualitySlider->SetMinValue(0.f);
    QualitySlider->SetMaxValue(4.f);
    QualitySlider->SetStepSize(1.f);
    AddAt(QualitySlider, FVector2D(390, 18), FVector2D(240, 30));
    QualitySlider->OnValueChanged.AddDynamic(this, &UFortniteMenuWidget::OnQualityChanged);

    FpsLabel = MakeLabel(TEXT("ФПС: 60"), FVector2D(20, 80), FVector2D(360, 40), 22, FLinearColor::White);
    FpsSlider = CreateWidget<USlider>(this, USlider::StaticClass());
    FpsSlider->SetMinValue(30.f);
    FpsSlider->SetMaxValue(120.f);
    FpsSlider->SetStepSize(30.f);
    AddAt(FpsSlider, FVector2D(390, 88), FVector2D(240, 30));
    FpsSlider->OnValueChanged.AddDynamic(this, &UFortniteMenuWidget::OnFpsChanged);

    SensLabel = MakeLabel(TEXT("Чувствительность: 1.0"), FVector2D(20, 150), FVector2D(360, 40), 22, FLinearColor::White);
    SensSlider = CreateWidget<USlider>(this, USlider::StaticClass());
    SensSlider->SetMinValue(0.5f);
    SensSlider->SetMaxValue(2.f);
    SensSlider->SetStepSize(0.1f);
    AddAt(SensSlider, FVector2D(390, 158), FVector2D(240, 30));
    SensSlider->OnValueChanged.AddDynamic(this, &UFortniteMenuWidget::OnSensitivityChanged);

    OutlineCheck = CreateWidget<UCheckBox>(this, UCheckBox::StaticClass());
    OutlineCheck->SetIsChecked(true);
    AddAt(OutlineCheck, FVector2D(20, 220), FVector2D(40, 40));
    OutlineCheck->OnCheckStateChanged.AddDynamic(this, &UFortniteMenuWidget::OnOutlineChanged);
    MakeLabel(TEXT("Контуры и тени"), FVector2D(70, 220), FVector2D(300, 40), 20, FLinearColor::White);

    MakeLabel(TEXT("Графика применяется сразу после нажатия"), FVector2D(20, 290), FVector2D(620, 40), 17,
        FLinearColor(0.70f, 0.80f, 0.95f));

    UButton* Apply = MakeButton(TEXT("ПРИМЕНИТЬ"), FVector2D(20, 360), FVector2D(290, 60), Green);
    UButton* Reset = MakeButton(TEXT("СБРОСИТЬ"), FVector2D(330, 360), FVector2D(290, 60), Red);
    Apply->OnClicked.AddDynamic(this, &UFortniteMenuWidget::ApplySettings);
    Reset->OnClicked.AddDynamic(this, &UFortniteMenuWidget::ResetSettings);

    MakeLabel(TEXT("Магазин: скины и мечи. Валюта - ЭКО."), FVector2D(20, 460), FVector2D(620, 40), 18,
        FLinearColor(0.70f, 0.80f, 0.95f));
    MakeLabel(TEXT("За место в катке: 1-е 300, 2-е 220, 3-е 160."), FVector2D(20, 505), FVector2D(620, 40), 18,
        FLinearColor(0.70f, 0.80f, 0.95f));

    RootCanvas = OldRoot;
}

void UFortniteMenuWidget::RefreshMenu()
{
    UFortniteGameInstance* GI = GetFortniteGI();
    if (GI != nullptr && WalletText != nullptr)
    {
        WalletText->SetText(FText::FromString(FString::Printf(TEXT("ЭКО: %d"), GI->GetEco())));
        PendingQuality = GI->GetQualityLevel();
        PendingFps = GI->GetFrameRateLimit();
        PendingSensitivity = GI->GetSensitivity();
        bPendingOutlines = GI->GetOutlines();

        if (QualitySlider != nullptr) QualitySlider->SetValue(static_cast<float>(PendingQuality));
        if (FpsSlider != nullptr) FpsSlider->SetValue(static_cast<float>(PendingFps));
        if (SensSlider != nullptr) SensSlider->SetValue(PendingSensitivity);
        if (OutlineCheck != nullptr) OutlineCheck->SetIsChecked(bPendingOutlines);
        if (QualityLabel != nullptr) QualityLabel->SetText(FText::FromString(TEXT("Качество: ") + UFortniteGraphicsSettings::QualityName(PendingQuality)));
        if (FpsLabel != nullptr) FpsLabel->SetText(FText::FromString(FString::Printf(TEXT("ФПС: %d"), PendingFps)));
        if (SensLabel != nullptr) SensLabel->SetText(FText::FromString(FString::Printf(TEXT("Чувствительность: %.1f"), PendingSensitivity)));
    }

    RebuildShop();
}

void UFortniteMenuWidget::RebuildShop()
{
    if (ItemList == nullptr)
    {
        return;
    }

    ItemList->ClearChildren();
    Proxies.Empty();

    UFortniteGameInstance* GI = GetFortniteGI();
    const TArray<FFortniteCosmetic>& List = CurrentTab == 1 ? UFortniteCosmetics::Swords() : UFortniteCosmetics::Skins();

    for (const FFortniteCosmetic& Item : List)
    {
        FString Label;
        FLinearColor Color;
        bool bEquipped = false;

        if (GI != nullptr)
        {
            bEquipped = CurrentTab == 1 ? GI->GetEquippedSword() == Item.Id : GI->GetEquippedSkin() == Item.Id;
        }

        if (bEquipped)
        {
            Label = Item.Name + TEXT("   [НАДЕТО]");
            Color = FLinearColor(0.20f, 0.55f, 0.30f, 1.f);
        }
        else if (GI != nullptr && GI->IsOwned(Item.Id))
        {
            Label = Item.Name + TEXT("   [НАДЕТЬ]");
            Color = FLinearColor(0.20f, 0.40f, 0.70f, 1.f);
        }
        else
        {
            Label = FString::Printf(TEXT("%s   %d ЭКО"), *Item.Name, Item.Price);
            Color = FLinearColor(0.60f, 0.28f, 0.12f, 1.f);
        }

        UButton* Button = MakeButton(Label, FVector2D(0, 0), FVector2D(640, 64), Color);

        UFortniteShopButtonProxy* Proxy = NewObject<UFortniteShopButtonProxy>(this);
        Proxy->ItemId = Item.Id;
        Proxy->bIsSword = CurrentTab == 1;
        Proxy->OnClickedItem.BindUObject(this, &UFortniteMenuWidget::HandleShopItem);
        Button->OnClicked.AddDynamic(Proxy, &UFortniteShopButtonProxy::HandleClick);
        Proxies.Add(Proxy);

        UVerticalBoxSlot* Slot = ItemList->AddChild(Button);
        Slot->SetPadding(FMargin(0.f, 6.f, 0.f, 0.f));
    }
}

void UFortniteMenuWidget::ShowResult(int32 Place, int32 Reward)
{
    if (StatusText != nullptr)
    {
        StatusText->SetText(FText::FromString(FString::Printf(TEXT("#%d  |  +%d ЭКО за катку"), Place, Reward)));
    }
    RefreshMenu();
}

void UFortniteMenuWidget::OnTabSkins()
{
    CurrentTab = 0;
    if (ItemScroll != nullptr) ItemScroll->SetVisibility(ESlateVisibility::Visible);
    if (SettingsPanel != nullptr) SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
    RebuildShop();
}

void UFortniteMenuWidget::OnTabSwords()
{
    CurrentTab = 1;
    if (ItemScroll != nullptr) ItemScroll->SetVisibility(ESlateVisibility::Visible);
    if (SettingsPanel != nullptr) SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
    RebuildShop();
}

void UFortniteMenuWidget::OnTabSettings()
{
    if (ItemScroll != nullptr) ItemScroll->SetVisibility(ESlateVisibility::Collapsed);
    if (SettingsPanel != nullptr) SettingsPanel->SetVisibility(ESlateVisibility::Visible);
    RefreshMenu();
}

void UFortniteMenuWidget::HandleShopItem(FString Id, bool bIsSword)
{
    UFortniteGameInstance* GI = GetFortniteGI();
    if (GI == nullptr)
    {
        return;
    }

    const TArray<FFortniteCosmetic>& List = bIsSword ? UFortniteCosmetics::Swords() : UFortniteCosmetics::Skins();
    const FFortniteCosmetic Item = UFortniteCosmetics::Find(List, Id);

    if (!GI->IsOwned(Id))
    {
        if (!GI->BuyItem(Id, bIsSword))
        {
            if (StatusText != nullptr) StatusText->SetText(FText::FromString(TEXT("Не хватает ЭКО")));
            return;
        }
        if (StatusText != nullptr) StatusText->SetText(FText::FromString(TEXT("Куплено: ") + Item.Name));
    }
    else
    {
        GI->EquipItem(Id, bIsSword);
        if (StatusText != nullptr) StatusText->SetText(FText::FromString(TEXT("Надето: ") + Item.Name));
    }

    RefreshMenu();
}

void UFortniteMenuWidget::OnQualityChanged(float Value)
{
    PendingQuality = FMath::RoundToInt(Value);
    if (QualityLabel != nullptr)
    {
        QualityLabel->SetText(FText::FromString(TEXT("Качество: ") + UFortniteGraphicsSettings::QualityName(PendingQuality)));
    }
}

void UFortniteMenuWidget::OnFpsChanged(float Value)
{
    PendingFps = FMath::RoundToInt(Value / 30.f) * 30;
    if (FpsLabel != nullptr)
    {
        FpsLabel->SetText(FText::FromString(FString::Printf(TEXT("ФПС: %d"), PendingFps)));
    }
}

void UFortniteMenuWidget::OnSensitivityChanged(float Value)
{
    PendingSensitivity = Value;
    if (SensLabel != nullptr)
    {
        SensLabel->SetText(FText::FromString(FString::Printf(TEXT("Чувствительность: %.1f"), PendingSensitivity)));
    }
}

void UFortniteMenuWidget::OnOutlineChanged(bool bValue)
{
    bPendingOutlines = bValue;
}

void UFortniteMenuWidget::ApplySettings()
{
    UFortniteGameInstance* GI = GetFortniteGI();
    if (GI == nullptr)
    {
        return;
    }

    GI->SetGraphicsSettings(PendingQuality, PendingFps, PendingSensitivity, bPendingOutlines);
    if (StatusText != nullptr)
    {
        StatusText->SetText(FText::FromString(TEXT("Графика применена: ") + UFortniteGraphicsSettings::QualityName(PendingQuality)));
    }
}

void UFortniteMenuWidget::ResetSettings()
{
    UFortniteGameInstance* GI = GetFortniteGI();
    if (GI == nullptr)
    {
        return;
    }

    GI->ResetProgress();
    RefreshMenu();
    if (StatusText != nullptr)
    {
        StatusText->SetText(FText::FromString(TEXT("Сброс. Стартовые 150 ЭКО")));
    }
}

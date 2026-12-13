#include "FortniteGraphicsSettings.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"
#include "HAL/IConsoleManager.h"

void UFortniteGraphicsSettings::Apply(int32 QualityLevel, int32 FrameRateLimit, bool bOutlines)
{
    QualityLevel = FMath::Clamp(QualityLevel, 0, 4);

    if (UGameUserSettings* Settings = GEngine != nullptr ? GEngine->GetGameUserSettings() : nullptr)
    {
        Settings->SetOverallScalabilityLevel(QualityLevel);
        Settings->SetViewDistanceQuality(QualityLevel);
        Settings->SetShadowQuality(FMath::Clamp(QualityLevel - 1, 0, 3));
        Settings->SetAntiAliasingQuality(FMath::Clamp(QualityLevel - 1, 0, 3));
        Settings->SetTextureQuality(QualityLevel);
        Settings->SetVisualEffectQuality(QualityLevel);
        Settings->SetPostProcessQuality(FMath::Clamp(QualityLevel - 1, 0, 3));
        Settings->SetFrameRateLimit(static_cast<float>(FrameRateLimit));
        Settings->SetVSyncEnabled(false);
        Settings->ApplySettings(false);
        Settings->SaveSettings();
    }

    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.MobileContentScaleFactor")))
    {
        CVar->Set(QualityLevel >= 3 ? 1.0f : 0.8f, ECVF_SetByCode);
    }
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.Shadow.CSM.MaxMobileCascades")))
    {
        CVar->Set(QualityLevel >= 3 ? 2 : 1, ECVF_SetByCode);
    }
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.AmbientOcclusionLevels")))
    {
        CVar->Set(bOutlines ? 2 : 0, ECVF_SetByCode);
    }
    if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.BloomQuality")))
    {
        CVar->Set(QualityLevel >= 3 ? 2 : 0, ECVF_SetByCode);
    }
}

void UFortniteGraphicsSettings::ApplyMobilePreset()
{
    Apply(3, 60, true);
}

FString UFortniteGraphicsSettings::QualityName(int32 QualityLevel)
{
    switch (FMath::Clamp(QualityLevel, 0, 4))
    {
        case 0: return TEXT("ОЧЕНЬ НИЗКО");
        case 1: return TEXT("НИЗКО");
        case 2: return TEXT("СРЕДНЕ");
        case 3: return TEXT("ВЫСОКО");
        default: return TEXT("ЭПИЧНО");
    }
}

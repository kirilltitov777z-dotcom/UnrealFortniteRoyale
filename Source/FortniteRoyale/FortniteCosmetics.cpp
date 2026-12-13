#include "FortniteCosmetics.h"

namespace
{
    FFortniteCosmetic MakeCosmetic(const TCHAR* Id, const TCHAR* Name, int32 Price,
        float R1, float G1, float B1, float R2, float G2, float B2)
    {
        FFortniteCosmetic Item;
        Item.Id = Id;
        Item.Name = Name;
        Item.Price = Price;
        Item.Primary = FLinearColor(R1, G1, B1, 1.f);
        Item.Secondary = FLinearColor(R2, G2, B2, 1.f);
        return Item;
    }
}

const TArray<FFortniteCosmetic>& UFortniteCosmetics::Skins()
{
    static TArray<FFortniteCosmetic> List;
    if (List.Num() == 0)
    {
        List.Add(MakeCosmetic(TEXT("skin_default"), TEXT("Стандарт"), 0, 0.25f, 0.55f, 0.95f, 0.95f, 0.95f, 0.95f));
        List.Add(MakeCosmetic(TEXT("skin_banana"), TEXT("Банановый Бандит"), 180, 1.f, 0.86f, 0.18f, 0.2f, 0.16f, 0.1f));
        List.Add(MakeCosmetic(TEXT("skin_alien"), TEXT("Зелёный Пришелец"), 320, 0.3f, 0.95f, 0.45f, 0.08f, 0.25f, 0.12f));
        List.Add(MakeCosmetic(TEXT("skin_neon"), TEXT("Неоновый Рейдер"), 420, 0.95f, 0.2f, 0.65f, 0.15f, 0.9f, 0.95f));
        List.Add(MakeCosmetic(TEXT("skin_hotdog"), TEXT("Хот-Дог"), 260, 0.95f, 0.38f, 0.12f, 1.f, 0.9f, 0.45f));
        List.Add(MakeCosmetic(TEXT("skin_robot"), TEXT("Робот-Клоун"), 380, 0.65f, 0.7f, 0.8f, 1.f, 0.25f, 0.2f));
        List.Add(MakeCosmetic(TEXT("skin_penguin"), TEXT("Пингвин-Босс"), 300, 0.1f, 0.12f, 0.18f, 1.f, 1.f, 1.f));
        List.Add(MakeCosmetic(TEXT("skin_camo"), TEXT("Камо-Гопник"), 340, 0.35f, 0.42f, 0.22f, 0.62f, 0.52f, 0.3f));
        List.Add(MakeCosmetic(TEXT("skin_flame"), TEXT("Огняный Фанат"), 460, 1.f, 0.32f, 0.08f, 1.f, 0.92f, 0.2f));
        List.Add(MakeCosmetic(TEXT("skin_ghost"), TEXT("Белый Призрак"), 520, 0.9f, 0.93f, 1.f, 0.4f, 0.5f, 0.7f));
        List.Add(MakeCosmetic(TEXT("skin_gold"), TEXT("Золотой Дядя"), 600, 1.f, 0.78f, 0.1f, 0.3f, 0.2f, 0.05f));
        List.Add(MakeCosmetic(TEXT("skin_grandma"), TEXT("Баба-Боец"), 240, 0.95f, 0.65f, 0.8f, 0.35f, 0.15f, 0.3f));
    }
    return List;
}

const TArray<FFortniteCosmetic>& UFortniteCosmetics::Swords()
{
    static TArray<FFortniteCosmetic> List;
    if (List.Num() == 0)
    {
        List.Add(MakeCosmetic(TEXT("sword_steel"), TEXT("Стальной Меч"), 0, 0.72f, 0.76f, 0.82f, 0.25f, 0.16f, 0.1f));
        List.Add(MakeCosmetic(TEXT("sword_fire"), TEXT("Меч Огня"), 280, 1.f, 0.3f, 0.06f, 1.f, 0.9f, 0.15f));
        List.Add(MakeCosmetic(TEXT("sword_ice"), TEXT("Ледяной Клинок"), 300, 0.35f, 0.85f, 1.f, 0.85f, 0.98f, 1.f));
        List.Add(MakeCosmetic(TEXT("sword_gold"), TEXT("Золотой Клинок"), 420, 1.f, 0.8f, 0.12f, 0.45f, 0.28f, 0.04f));
        List.Add(MakeCosmetic(TEXT("sword_neon"), TEXT("Неоновый Катана"), 500, 0.95f, 0.15f, 0.7f, 0.15f, 0.95f, 0.85f));
        List.Add(MakeCosmetic(TEXT("sword_toxic"), TEXT("Ядовитый Меч"), 360, 0.45f, 0.95f, 0.15f, 0.08f, 0.25f, 0.05f));
    }
    return List;
}

FFortniteCosmetic UFortniteCosmetics::Find(const TArray<FFortniteCosmetic>& List, const FString& Id)
{
    for (const FFortniteCosmetic& Item : List)
    {
        if (Item.Id == Id)
        {
            return Item;
        }
    }
    return List.Num() > 0 ? List[0] : FFortniteCosmetic();
}

#include "FortniteFighter.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AFortniteFighter::AFortniteFighter()
{
    PrimaryActorTick.bCanEverTick = true;

    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    RootComponent = Body;

    Sword = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sword"));
    Sword->SetupAttachment(Body);
    Sword->SetRelativeLocation(FVector(60.f, 0.f, 0.f));
    Sword->SetRelativeRotation(FRotator(0.f, 0.f, 90.f));
    Sword->SetRelativeScale3D(FVector(0.12f, 0.12f, 1.4f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

    if (Cylinder.Succeeded()) Body->SetStaticMesh(Cylinder.Object);
    if (Cube.Succeeded()) Sword->SetStaticMesh(Cube.Object);
    if (ShapeMaterial.Succeeded())
    {
        Body->SetMaterial(0, ShapeMaterial.Object);
        Sword->SetMaterial(0, ShapeMaterial.Object);
    }

    Body->SetRelativeScale3D(FVector(0.6f, 0.6f, 1.2f));
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Sword->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AFortniteFighter::ApplyCosmetics(const FFortniteCosmetic& Skin, const FFortniteCosmetic& SwordSkin)
{
    if (BodyMaterial == nullptr)
    {
        BodyMaterial = Body->CreateDynamicMaterialInstance(0);
    }
    if (SwordMaterial == nullptr)
    {
        SwordMaterial = Sword->CreateDynamicMaterialInstance(0);
    }

    if (BodyMaterial != nullptr)
    {
        BodyMaterial->SetVectorParameterValue(TEXT("Color"), Skin.Primary);
        BodyMaterial->SetVectorParameterValue(TEXT("BaseColor"), Skin.Primary);
    }
    if (SwordMaterial != nullptr)
    {
        SwordMaterial->SetVectorParameterValue(TEXT("Color"), SwordSkin.Primary);
        SwordMaterial->SetVectorParameterValue(TEXT("BaseColor"), SwordSkin.Primary);
    }
}

void AFortniteFighter::TakeDamage(float Amount)
{
    if (!bAlive || Amount <= 0.f)
    {
        return;
    }

    if (Shield > 0.f)
    {
        float Absorbed = FMath::Min(Shield, Amount);
        Shield -= Absorbed;
        Amount -= Absorbed;
    }

    Health -= Amount;
    if (Health <= 0.f)
    {
        Health = 0.f;
        bAlive = false;
        SetActorHiddenInGame(true);
    }
}

void AFortniteFighter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    AttackCooldown = FMath::Max(0.f, AttackCooldown - DeltaTime);
}

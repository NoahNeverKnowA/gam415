// Fill out your copyright notice in the Description page of Project Settings.

#include "CubeDMiMod.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/KismetMathLibrary.h"
#include "firstperson415Character.h"

// Sets default values
ACubeDMiMod::ACubeDMiMod()
{
	// Set this actor to call Tick() every frame.
	PrimaryActorTick.bCanEverTick = true;

	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	cubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cube Mesh"));

	RootComponent = boxComp;
	cubeMesh->SetupAttachment(boxComp);
}

// Called when the game starts or when spawned
void ACubeDMiMod::BeginPlay()
{
	Super::BeginPlay();

	boxComp->OnComponentBeginOverlap.AddDynamic(this, &ACubeDMiMod::OnOverlapBegin);

	if (baseMat)
	{
		dmiMat = UMaterialInstanceDynamic::Create(baseMat, this);
	}

	if (cubeMesh && dmiMat)
	{
		cubeMesh->SetMaterial(0, dmiMat);
	}
}

// Called every frame
void ACubeDMiMod::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACubeDMiMod::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	Afirstperson415Character* overlappedActor =
		Cast<Afirstperson415Character>(OtherActor);

	if (overlappedActor)
	{
		float ranNumX =
			UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		float ranNumY =
			UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		float ranNumZ =
			UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		FLinearColor randColor(ranNumX, ranNumY, ranNumZ, 1.f);

		if (dmiMat)
		{
			dmiMat->SetVectorParameterValue("Color", randColor);
			dmiMat->SetScalarParameterValue("Darkness", ranNumX);
		}
	}
}
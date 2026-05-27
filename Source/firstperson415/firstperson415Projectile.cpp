// Copyright Epic Games, Inc. All Rights Reserved.

#include "firstperson415Projectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"

Afirstperson415Projectile::Afirstperson415Projectile()
{
	// Use a sphere as a simple collision representation
	CollisionComp =
		CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));

	CollisionComp->InitSphereRadius(5.0f);
	CollisionComp->BodyInstance.SetCollisionProfileName("Projectile");

	CollisionComp->OnComponentHit.AddDynamic(
		this,
		&Afirstperson415Projectile::OnHit
	);

	// Players can't walk on it
	CollisionComp->SetWalkableSlopeOverride(
		FWalkableSlopeOverride(WalkableSlope_Unwalkable, 0.f)
	);

	CollisionComp->CanCharacterStepUpOn = ECB_No;

	// Set as root component
	RootComponent = CollisionComp;

	// Ball Mesh
	ballMesh =
		CreateDefaultSubobject<UStaticMeshComponent>(
			TEXT("Ball Mesh")
		);

	ballMesh->SetupAttachment(CollisionComp);

	// Projectile movement
	ProjectileMovement =
		CreateDefaultSubobject<UProjectileMovementComponent>(
			TEXT("ProjectileComp")
		);

	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 3000.f;
	ProjectileMovement->MaxSpeed = 3000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = true;

	// Die after 3 seconds
	InitialLifeSpan = 3.0f;
}

void Afirstperson415Projectile::OnHit(
	UPrimitiveComponent* HitComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	// Add impulse if physics object
	if (
		OtherActor &&
		OtherActor != this &&
		OtherComp &&
		OtherComp->IsSimulatingPhysics()
		)
	{
		OtherComp->AddImpulseAtLocation(
			GetVelocity() * 100.0f,
			GetActorLocation()
		);
	}

	// Spawn decal splatter
	if (OtherActor && baseMat)
	{
		float ranNumX =
			UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		float ranNumY =
			UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		float ranNumZ =
			UKismetMathLibrary::RandomFloatInRange(0.f, 1.f);

		float frameNum =
			UKismetMathLibrary::RandomFloatInRange(0.f, 3.f);

		FLinearColor randColor(
			ranNumX,
			ranNumY,
			ranNumZ,
			1.f
		);

		UDecalComponent* Decal =
			UGameplayStatics::SpawnDecalAtLocation(
				GetWorld(),
				baseMat,
				FVector(
					UKismetMathLibrary::RandomFloatInRange(
						20.f,
						40.f
					)
				),
				Hit.Location,
				Hit.Normal.Rotation(),
				0.f
			);

		if (Decal)
		{
			UMaterialInstanceDynamic* MatInstance =
				Decal->CreateDynamicMaterialInstance();

			if (MatInstance)
			{
				MatInstance->SetVectorParameterValue(
					"Color",
					randColor
				);

				MatInstance->SetScalarParameterValue(
					"Frame",
					frameNum
				);
			}
		}
	}

	Destroy();
}
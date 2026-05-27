// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "firstperson415Projectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;
class UMaterialInterface;

UCLASS(config = Game)
class FIRSTPERSON415_API Afirstperson415Projectile : public AActor
{
	GENERATED_BODY()

protected:

	/** Sphere collision component */
	UPROPERTY(VisibleDefaultsOnly, Category = Projectile)
	USphereComponent* CollisionComp;

	/** Projectile movement component */
	UPROPERTY(
		VisibleAnywhere,
		BlueprintReadOnly,
		Category = Movement,
		meta = (AllowPrivateAccess = "true")
	)
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* ballMesh;

	UPROPERTY(EditAnywhere, Category = Decal)
	UMaterialInterface* baseMat;

public:

	Afirstperson415Projectile();

	/** called when projectile hits something */
	UFUNCTION()
	void OnHit(
		UPrimitiveComponent* HitComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit
	);

	/** Returns CollisionComp subobject **/
	USphereComponent* GetCollisionComp() const
	{
		return CollisionComp;
	}

	/** Returns ProjectileMovement subobject **/
	UProjectileMovementComponent* GetProjectileMovement() const
	{
		return ProjectileMovement;
	}
};
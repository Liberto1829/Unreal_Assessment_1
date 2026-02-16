#include "Projectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	SetRootComponent(CollisionComp);

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(CollisionComp);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionComp->OnComponentHit.AddDynamic(this, &AProjectile::OnProjectileHit);
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AProjectile::OnProjectileOverlap);
}

void AProjectile::OnProjectileHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
                                  UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner()) return;

	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation());
	}
	
	Explode(Hit.ImpactPoint);
	Destroy();
}

void AProjectile::OnProjectileOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner()) return;

	UGameplayStatics::ApplyDamage(OtherActor, Damage,
		GetInstigatorController(), this, nullptr);

	if (ACharacter* HitCharacter = Cast<ACharacter>(OtherActor))
	{
		FVector KnockbackDir = (OtherActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		KnockbackDir.Z = 0.3f;
		KnockbackDir.Normalize();
		HitCharacter->LaunchCharacter(KnockbackDir * KnockbackForce, true, true);
	}

	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation());
	}

	Destroy();
}

void AProjectile::Explode(const FVector& Location)
{
	TArray<AActor*> IgnoreActors;
	IgnoreActors.Add(this);

	UGameplayStatics::ApplyRadialDamage(
		GetWorld(),
		Damage,
		Location,
		ExplosionRadius,
		nullptr,
		IgnoreActors,
		this,
		GetInstigatorController(),
		true,
		ECC_Visibility
	);

	TArray<FHitResult> HitResults;
	FCollisionShape CollisionShape;
	CollisionShape.SetSphere(ExplosionRadius);

	if (GetWorld()->SweepMultiByChannel(HitResults, Location, Location,
		FQuat::Identity, ECC_WorldDynamic, CollisionShape))
	{
		TArray<AActor*> ProcessedActors;
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (!HitActor || ProcessedActors.Contains(HitActor)) continue;
			ProcessedActors.Add(HitActor);

			if (ACharacter* HitCharacter = Cast<ACharacter>(HitActor))
			{
				FVector KnockbackDir = (HitActor->GetActorLocation() - Location).GetSafeNormal();
				KnockbackDir.Z = 0.3f;
				KnockbackDir.Normalize();
				HitCharacter->LaunchCharacter(KnockbackDir * KnockbackForce, true, true);
			}
		}
	}

	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, Location);
	}
}

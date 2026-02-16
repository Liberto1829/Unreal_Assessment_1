#include "DestructibleActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/StaticMeshActor.h"

ADestructibleActor::ADestructibleActor()
{
	PrimaryActorTick.bCanEverTick = false;

	IntactMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("IntactMesh"));
	SetRootComponent(IntactMesh);

	CurrentHealth = MaxHealth;
}

float ADestructibleActor::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	if (bIsDestroyed) return 0.0f;

	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	CurrentHealth = FMath::Clamp(CurrentHealth - ActualDamage, 0.0f, MaxHealth);

	if (CurrentHealth <= 0.0f)
	{
		DestroyObject();
	}

	return ActualDamage;
}

void ADestructibleActor::DestroyObject()
{
	if (bIsDestroyed) return;

	bIsDestroyed = true;

	if (DestructionSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DestructionSound, GetActorLocation());
	}

	SpawnDebris(GetActorLocation());

	IntactMesh->SetVisibility(false);
	IntactMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	SetLifeSpan(DebrisLifespan);
}

void ADestructibleActor::SpawnDebris(const FVector& Origin)
{
	if (!DebrisMesh) return;

	for (int32 i = 0; i < DebrisCount; ++i)
	{
		// Random offset from origin
		FVector SpawnLocation = Origin + FMath::VRand() * FMath::RandRange(10.0f, 50.0f);
		FRotator SpawnRotation = FRotator(FMath::RandRange(0.0f, 360.0f),
			FMath::RandRange(0.0f, 360.0f), FMath::RandRange(0.0f, 360.0f));

		// Spawn a debris actor
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		AActor* DebrisActor = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(),
			SpawnLocation, SpawnRotation, SpawnParams);

		if (DebrisActor)
		{
			UStaticMeshComponent* DebrisMeshComp = NewObject<UStaticMeshComponent>(DebrisActor);
			DebrisMeshComp->SetStaticMesh(DebrisMesh);
			DebrisMeshComp->SetWorldLocation(SpawnLocation);
			DebrisMeshComp->SetWorldScale3D(DebrisScale);
			DebrisMeshComp->SetSimulatePhysics(true);
			DebrisMeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			DebrisMeshComp->SetCollisionResponseToAllChannels(ECR_Block);
			DebrisMeshComp->RegisterComponent();
			DebrisActor->SetRootComponent(DebrisMeshComp);

			DebrisMeshComp->AddRadialImpulse(
				Origin,
				300.0f,
				DebrisImpulseStrength,
				ERadialImpulseFalloff::RIF_Linear,
				true
			);

			DebrisActor->SetLifeSpan(DebrisLifespan);
		}
	}
}

#include "EnemyCharacter.h"

#include "TimerManager.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Unreal_Assessment_1/Core/ShooterGameMode.h"
#include "Unreal_Assessment_1/Weapons/Projectile.h"

AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	MuzzlePoint->SetupAttachment(GetMesh());
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	GetCharacterMovement()->MaxWalkSpeed = BaseMoveSpeed;
}

float AEnemyCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	if (bIsDead) return 0.0f;

	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);

	if (CurrentHealth <= 0.0f)
	{
		Die();
	}

	return DamageAmount;
}

float AEnemyCharacter::GetHealthPercent() const
{
	if (MaxHealth <= 0.0f) return 0.0f;
	return CurrentHealth / MaxHealth;
}

void AEnemyCharacter::ShootAtPlayer()
{
	if (bIsDead || !bCanAttack || !EnemyProjectileClass) return;

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn) return;

	FVector SpawnLocation = MuzzlePoint->GetComponentLocation();

	FVector Direction = (PlayerPawn->GetActorLocation() - SpawnLocation).GetSafeNormal();
	FRotator SpawnRotation = Direction.Rotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;

	GetWorld()->SpawnActor<AProjectile>(EnemyProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);

	// Play shoot animation montage
	if (ShootMontage)
	{
		PlayAnimMontage(ShootMontage);
	}

	if (ShootSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ShootSound, GetActorLocation());
	}

	bCanAttack = false;
	GetWorldTimerManager().SetTimer(AttackCooldownHandle, this,
		&AEnemyCharacter::ResetAttackCooldown, AttackCooldown, false);
}

void AEnemyCharacter::ResetAttackCooldown()
{
	bCanAttack = true;
}

void AEnemyCharacter::Die()
{
	if (bIsDead) return;

	bIsDead = true;

	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation());
	}

	if (AShooterGameMode* GM = Cast<AShooterGameMode>(UGameplayStatics::GetGameMode(this)))
	{
		GM->OnEnemyKilled();
	}

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->StopMovementImmediately();

	SetLifeSpan(2.0f);
}

void AEnemyCharacter::ApplyDifficultyMultiplier(float Multiplier)
{
	GetCharacterMovement()->MaxWalkSpeed = BaseMoveSpeed * Multiplier;
}

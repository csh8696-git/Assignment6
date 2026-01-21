// Fill out your copyright notice in the Description page of Project Settings.
#include "BlinkPlatform.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/AudioComponent.h"
#include "Engine//World.h"
#include "TimerManager.h"

// Sets default values
ABlinkPlatform::ABlinkPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	StaticMeshComp->SetNotifyRigidBodyCollision(true);
	StaticMeshComp->SetGenerateOverlapEvents(false);

	StaticMeshComp->SetCollisionProfileName(TEXT("BlockAll"));

	OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
	OverlapBox->SetupAttachment(SceneRoot);

	OverlapBox->SetCollisionProfileName(TEXT("Trigger"));
	OverlapBox->SetGenerateOverlapEvents(true);


	AudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComp"));
	AudioComp->SetupAttachment(SceneRoot);
}

// Called when the game starts or when spawned
void ABlinkPlatform::BeginPlay()
{
	Super::BeginPlay();

	OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &ABlinkPlatform::OnOveerlapBegin);
}

void ABlinkPlatform::OnOveerlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool BFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor || OtherActor == this)
		return;

	if (bIsCollapsed)
		return;

	StartCollapserTimer();
}

void ABlinkPlatform::StartCollapserTimer()
{
	GetWorld()->GetTimerManager().SetTimer(
		CollapseTimerHandle,
		this,
		&ABlinkPlatform::Collapse,
		CollapsDelay,
		false
	);
}

void ABlinkPlatform::Collapse()
{
	bIsCollapsed = true;

	StaticMeshComp->SetVisibility(false);
	StaticMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	StartRestoreTimer();
}

void ABlinkPlatform::StartRestoreTimer()
{
	GetWorld()->GetTimerManager().SetTimer(
		RestoreTimerHandle,
		this,
		&ABlinkPlatform::Restore,
		RestoreDelay,
		false
	);
}

void ABlinkPlatform::Restore()
{
	StaticMeshComp->SetVisibility(true);
	StaticMeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	bIsCollapsed = false;
}


// Called every frame
void ABlinkPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


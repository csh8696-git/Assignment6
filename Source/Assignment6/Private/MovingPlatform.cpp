// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioComponent.h"


// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	AudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComp"));
	AudioComp->SetupAttachment(SceneRoot);

	//static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("g"));
	//if (MeshAsset.Succeeded())
	//{
	//	StaticMeshcomp->SetStaticMesh(MeshAsset.Object);
	//}
	MaxRange = 400.f;
	MoveSpeed = 300.f;
	MoveAxis = FVector(0.f, 1.f, 0.f);
	StartLocation = GetActorLocation();
}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddActorWorldOffset(MoveAxis * MoveSpeed * DeltaTime);

	float Distance = FVector::Dist(GetActorLocation(), StartLocation);
	if (Distance >= MaxRange)
	{
		MoveAxis *= -1.f;
		StartLocation = GetActorLocation();
	}
}


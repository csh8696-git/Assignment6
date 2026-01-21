// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class USceneComponent;
class UStaticMeshComponent;
class UAudioComponent;

#include "MovingPlatform.generated.h"

UCLASS(Blueprintable, BlueprintType)
class ASSIGNMENT6_API AMovingPlatform : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Information")
	UAudioComponent* AudioComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|MoveSettings")
	float MaxRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|MoveSettings")
	float MoveSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|MoveSettings")
	FVector MoveAxis;
	FVector StartLocation;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

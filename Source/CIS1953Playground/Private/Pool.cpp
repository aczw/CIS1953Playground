// Fill out your copyright notice in the Description page of Project Settings.

#include "Pool.h"

// Sets default values
APool::APool()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void APool::SpawnActorFromPool()
{
  int NextFreeActor = -1;

  for (int i = 0; i < ActiveTracker.Num(); ++i) {
    if (!ActiveTracker[i]) {
      NextFreeActor = i;
      ActiveTracker[i] = true;
      break;
    }
  }

  // No available actors to spawn
  if (NextFreeActor == -1) {
    GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, "No more free actors in pool!");
    return;
  }

  FString TextString = "Spawned actor " + FString::FromInt(NextFreeActor) + " from pool!";
  GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TextString);
  Pool[NextFreeActor]->SetActorHiddenInGame(false);
}

void APool::ReleaseActorFromPool()
{
  int NextUsedActor = -1;

  for (int i = 0; i < ActiveTracker.Num(); ++i) {
    if (ActiveTracker[i]) {
      NextUsedActor = i;
      ActiveTracker[i] = false;
      break;
    }
  }

  if (NextUsedActor == -1) {
    GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, "No actors are being used from the pool!");
    return;
  }

  FString TextString = "Released actor " + FString::FromInt(NextUsedActor) + " back into pool!";
  GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TextString);
  Pool[NextUsedActor]->SetActorHiddenInGame(true);
}

// Called when the game starts or when spawned
void APool::BeginPlay()
{
	Super::BeginPlay();

  FVector SpawnLocation(0.f);
	
  for (int i = 0; i < Capacity; ++i) {
    AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(ActorToSpawn, SpawnLocation, FRotator::ZeroRotator);
    SpawnedActor->SetActorHiddenInGame(true);

    Pool.Add(SpawnedActor);
    ActiveTracker.Add(false);
  }

  FString TextString = "Initialized " + FString::FromInt(Capacity) + " actors in the pool!";
  GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TextString);
}

// Called every frame
void APool::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

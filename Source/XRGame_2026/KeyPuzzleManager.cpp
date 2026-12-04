// Fill out your copyright notice in the Description page of Project Settings.


#include "KeyPuzzleManager.h"

// Sets default values
AKeyPuzzleManager::AKeyPuzzleManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AKeyPuzzleManager::BeginPlay()
{
	Super::BeginPlay();
	Placed.Init(-1, NumSockets);
	GenerateNewSolution();
}

void AKeyPuzzleManager::GenerateNewSolution()
{
	const TArray<int32> Previous = Solution;
	Solution.Reset();

	for (int32 i = 0; i < NumSockets; ++i)
	{
		Solution.Add(i);
	}

	do
	{
		for (int32 i = NumSockets - 1; i > 0; --i)
		{
			Solution.Swap(i, FMath::RandRange(0, i));
		}
	} while (Solution == Previous); //min size of the solution keys should be >1
}

bool AKeyPuzzleManager::IsSolved() const
{
	return Placed == Solution;
}

void AKeyPuzzleManager::NotifyKeyPlaced(int32 SocketIndex, int32 KeyID)
{
	if (!Placed.IsValidIndex(SocketIndex)) return;
	Placed[SocketIndex] = KeyID;

	if (Placed.Contains(-1)) return;

	if (IsSolved())
	{
		OnPuzzleSolved.Broadcast();
		Placed.Init(-1, NumSockets);
		GenerateNewSolution();
	}
	else
	{
		OnPuzzleFailed.Broadcast();
	}
}

void AKeyPuzzleManager::NotifyKeyRemoved(int32 SocketIndex)
{
	if (Placed.IsValidIndex(SocketIndex))
	{
		Placed[SocketIndex] = -1;
	}
}




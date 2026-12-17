#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UF27Ball.generated.h"

UCLASS()
class ULTIMATEFOOTBALL27_API AUF27Ball : public AActor
{
    GENERATED_BODY()

public:
    AUF27Ball();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UStaticMeshComponent* BallMesh;

    void Kick(const FVector& Direction, float Power);
    void ResetBall(const FVector& NewLocation);
};

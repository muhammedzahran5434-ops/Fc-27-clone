#include "UF27Ball.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AUF27Ball::AUF27Ball()
{
    PrimaryActorTick.bCanEverTick = false;

    BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
    RootComponent = BallMesh;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(
        TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        BallMesh->SetStaticMesh(SphereMesh.Object);
    }

    BallMesh->SetRelativeScale3D(FVector(0.22f));
    BallMesh->SetSimulatePhysics(true);
    BallMesh->SetEnableGravity(true);
    BallMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
    BallMesh->SetLinearDamping(0.18f);
    BallMesh->SetAngularDamping(0.12f);
    BallMesh->SetNotifyRigidBodyCollision(true);
}

void AUF27Ball::Kick(const FVector& Direction, float Power)
{
    if (!BallMesh) return;

    const FVector Impulse = Direction.GetSafeNormal() * Power
        + FVector(0.0f, 0.0f, Power * 0.12f);
    BallMesh->WakeAllRigidBodies();
    BallMesh->AddImpulse(Impulse, NAME_None, true);
}

void AUF27Ball::ResetBall(const FVector& NewLocation)
{
    SetActorLocation(NewLocation);
    BallMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
    BallMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
    BallMesh->WakeAllRigidBodies();
}

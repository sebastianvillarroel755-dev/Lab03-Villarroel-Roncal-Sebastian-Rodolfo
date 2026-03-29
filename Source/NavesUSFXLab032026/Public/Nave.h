#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nave.generated.h"

// Clase de cada nave del contenedor
// Tiene 3 tipos de movimiento distintos que se asignan al spawnar
// Cuando el GameMode lo ordena se forma frente al Pawn 5 segundos
// y despues vuelve a su movimiento original
UCLASS()
class NAVESUSFXLAB032026_API ANave : public AActor
{
    GENERATED_BODY()

public:
    ANave(); // Crea la nave con su figura de toro y activa el movimiento

    // La figura 3D que se ve en el nivel, es un toro del StarterContent
    UPROPERTY(VisibleAnywhere)
        UStaticMeshComponent* Malla;

    // Que tan rapido se mueve, aplica para los 3 tipos de movimiento
    UPROPERTY(EditAnywhere, Category = "Nave")
        float Velocidad = 200.0f;

    // Define como se mueve esta nave cuando esta en modo autonomo
    // 0 = zigzag con seno, 1 = circulos, 2 = cambia direccion sola
    // El GameMode lo asigna al spawnar rotando entre las 20 naves
    UPROPERTY(EditAnywhere, Category = "Nave")
        int32 TipoMovimiento = 0;

    // El GameMode llama esto para mandar la nave a su posicion en la formacion
    void ActivarFormacion(FVector PosicionDestino);

    // El GameMode llama esto para que la nave retome su movimiento original
    void DesactivarFormacion();

protected:
    virtual void BeginPlay() override; // Guarda posicion inicial y valores aleatorios

public:
    virtual void Tick(float DeltaTime) override; // Decide cada frame si formar o moverse solo

private:
    // Si es true va a su posicion en la formacion, si es false se mueve solo
    bool bEnFormacion = false;

    // Donde tiene que ir cuando el GameMode activa la formacion
    FVector PosicionFormacion;

    // Distancia minima para considerar que llego a su posicion en la formacion
    float Tolerancia = 40.0f;

    // Se acumula cada frame para calcular las oscilaciones con seno
    float TiempoZigzag = 0.0f;

    // Direccion en la que avanza, es aleatoria y distinta para cada nave
    FVector DireccionBase;

    // Donde aparecio la nave, se usa como centro del movimiento circular
    // y como referencia para el rebote cuando se aleja demasiado
    FVector PosicionInicial;

    // Corre el movimiento segun el TipoMovimiento que tiene asignado
    void MoverAutonomo(float DeltaTime);

    // Mueve la nave en linea recta hacia su posicion en la formacion
    void MoverHaciaFormacion(float DeltaTime);
};
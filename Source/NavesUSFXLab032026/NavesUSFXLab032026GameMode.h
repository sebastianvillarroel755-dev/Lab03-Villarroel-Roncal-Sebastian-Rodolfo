#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesUSFXLAB032026GameMode.generated.h"

// GameMode del laboratorio 3
// Maneja el ciclo completo:
// 5 seg movimiento autonomo → 5 seg formacion → 5 seg autonomo → ...
UCLASS(MinimalAPI)
class ANavesUSFXLAB032026GameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ANavesUSFXLAB032026GameMode(); // Asigna el Pawn del jugador por defecto

    virtual void BeginPlay() override; // Spawna las 20 naves e inicia el ciclo

private:
    // Contenedor que almacena las referencias a las 20 naves
    // se usa para hablarle a todas en ActivarFormacion y DesactivarFormacion
    TArray<AActor*> Naves;

    // Timer que activa la formacion despues de 5 seg de movimiento autonomo
    FTimerHandle TimerFormacion;

    // Timer que desactiva la formacion despues de 5 seg formadas
    FTimerHandle TimerRegresar;

    // Referencia al jugador para calcular donde poner la formacion
    APawn* PlayerPawn;

    // Crea las 20 naves en posiciones aleatorias con tipos de movimiento distintos
    void SpawnNaves();

    // Manda a las 20 naves a sus posiciones en la cuadricula frente al Pawn
    void ActivarFormacion();

    // Libera a las 20 naves para que retomen su movimiento original
    void DesactivarFormacion();
};
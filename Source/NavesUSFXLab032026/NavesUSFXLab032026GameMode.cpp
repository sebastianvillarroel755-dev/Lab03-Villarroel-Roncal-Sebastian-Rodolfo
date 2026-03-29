#include "NavesUSFXLAB032026GameMode.h"
#include "NavesUSFXLab032026Pawn.h"
#include "Nave.h"
#include "Kismet/GameplayStatics.h"

// Asigna el Pawn del jugador al arrancar
ANavesUSFXLAB032026GameMode::ANavesUSFXLAB032026GameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ANavesUSFXLab032026Pawn::StaticClass();
}

// Corre una vez al iniciar el nivel
// Spawna las 20 naves y arranca el ciclo esperando 5 seg antes de la primera formacion
void ANavesUSFXLAB032026GameMode::BeginPlay()
{
    Super::BeginPlay();

    // Guardar referencia al jugador para calcular la formacion
    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

    // Crear las 20 naves en el escenario
    SpawnNaves();

    // Esperar 5 segundos de movimiento autonomo antes de la primera formacion
    GetWorldTimerManager().SetTimer(
        TimerFormacion,
        this,
        &ANavesUSFXLAB032026GameMode::ActivarFormacion,
        5.0f,
        false); // No repetir, se reactiva manualmente en DesactivarFormacion
}

// Crea 20 naves en posiciones aleatorias del escenario
// Cada una recibe un tipo de movimiento diferente rotando entre 0, 1 y 2
// 0=zigzag, 1=circular, 2=aleatorio
void ANavesUSFXLAB032026GameMode::SpawnNaves()
{
    UWorld* World = GetWorld();
    if (!World) return;

    for (int32 i = 0; i < 20; i++)
    {
        // Posicion aleatoria para que no salgan todas en el mismo lugar
        float X = FMath::RandRange(-800.0f, 800.0f);
        float Y = FMath::RandRange(-800.0f, 800.0f);
        FVector Posicion(X, Y, 100.0f);

        // SpawnActor crea un objeto de ANave en el mundo
        AActor* NuevaNave = World->SpawnActor<ANave>(
            ANave::StaticClass(),
            Posicion,
            FRotator::ZeroRotator);

        if (NuevaNave)
        {
            // Asignar tipo de movimiento rotando entre 0, 1 y 2
            // asi las 20 naves quedan distribuidas entre los 3 tipos
            ANave* Nave = Cast<ANave>(NuevaNave);
            if (Nave)
                Nave->TipoMovimiento = i % 3;

            // Guardar en el contenedor para poder hablarle despues
            Naves.Add(NuevaNave);
            UE_LOG(LogTemp, Warning, TEXT("Nave %d spawneada tipo %d"), i, i % 3);
        }
    }
}

// Manda a las 20 naves a formarse en cuadricula frente al Pawn
// Se llama despues de 5 segundos de movimiento autonomo
// Luego activa el timer para volver al movimiento en 5 segundos mas
void ANavesUSFXLAB032026GameMode::ActivarFormacion()
{
    if (!PlayerPawn) return;

    FVector  UbicacionPawn = PlayerPawn->GetActorLocation();
    FRotator RotacionPawn = PlayerPawn->GetActorRotation();
    FVector  Frente = RotacionPawn.Vector();

    // Centro de la formacion: 500 unidades frente al jugador
    FVector CentroFormacion = UbicacionPawn + (Frente * -500.0f);

    for (int32 i = 0; i < Naves.Num(); i++)
    {
        ANave* Nave = Cast<ANave>(Naves[i]);
        if (!Nave) continue;

        // Calcular la posicion de cada nave en la cuadricula de 5x4
        float OffsetX = (i % 5) * 150.0f - 300.0f;
        float OffsetY = (i / 5) * 150.0f - 225.0f;

        // Rotar el offset segun donde mira el jugador
        FVector PosicionFormacion = CentroFormacion +
            RotacionPawn.RotateVector(FVector(OffsetX, OffsetY, 0.0f));

        Nave->ActivarFormacion(PosicionFormacion);
    }

    UE_LOG(LogTemp, Warning, TEXT("Formacion activada!"));

    // Volver al movimiento autonomo despues de 5 segundos formadas
    GetWorldTimerManager().SetTimer(
        TimerRegresar,
        this,
        &ANavesUSFXLAB032026GameMode::DesactivarFormacion,
        5.0f,
        false);
}

// Libera a todas las naves para que retomen su movimiento original
// Luego espera 5 segundos y vuelve a activar la formacion
// Esto mantiene el ciclo corriendo indefinidamente
void ANavesUSFXLAB032026GameMode::DesactivarFormacion()
{
    for (AActor* Actor : Naves)
    {
        ANave* Nave = Cast<ANave>(Actor);
        if (Nave)
            Nave->DesactivarFormacion();
    }

    UE_LOG(LogTemp, Warning, TEXT("Naves de regreso al movimiento original!"));

    // Esperar 5 segundos de movimiento autonomo antes de volver a formar
    GetWorldTimerManager().SetTimer(
        TimerFormacion,
        this,
        &ANavesUSFXLAB032026GameMode::ActivarFormacion,
        5.0f,
        false);
}
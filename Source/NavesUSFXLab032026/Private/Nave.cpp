#include "Nave.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Se crea la nave con la figura de toro y se activa el Tick para que se mueva
ANave::ANave()
{
    PrimaryActorTick.bCanEverTick = true;

    // Crear el componente visual y ponerlo como raiz
    Malla = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malla"));
    RootComponent = Malla;

    // Cargar la figura de toro del StarterContent automaticamente
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));
    if (MallaAsset.Succeeded())
    {
        Malla->SetStaticMesh(MallaAsset.Object);
    }
}

// Corre una sola vez al iniciar el nivel
// Guarda la posicion inicial y asigna valores aleatorios
// para que cada nave arranque diferente aunque sea del mismo tipo
void ANave::BeginPlay()
{
    Super::BeginPlay();

    // Guardar donde aparecio, se usa como centro del circular y para el rebote
    PosicionInicial = GetActorLocation();

    // Direccion aleatoria para que no vayan todas al mismo lado
    DireccionBase = FVector(
        FMath::RandRange(-1.0f, 1.0f),
        FMath::RandRange(-1.0f, 1.0f),
        0.0f).GetSafeNormal();

    // Fase inicial aleatoria para que las oscilaciones de cada nave sean distintas
    TiempoZigzag = FMath::RandRange(0.0f, 6.28f);
}

// Corre cada frame
// Si esta en formacion va a su posicion, si no corre su movimiento propio
void ANave::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bEnFormacion)
        MoverHaciaFormacion(DeltaTime);
    else
        MoverAutonomo(DeltaTime);
}

// Corre el movimiento segun el tipo que le asigno el GameMode
// Tipo 0: zigzag, avanza y oscila de lado a lado usando seno
// Tipo 1: circular, da vueltas alrededor de donde aparecio
// Tipo 2: aleatorio, cambia de direccion sola cada cierto tiempo
void ANave::MoverAutonomo(float DeltaTime)
{
    TiempoZigzag += DeltaTime * 2.0f;
    FVector UbicacionActual = GetActorLocation();

    if (TipoMovimiento == 0)
    {
        // ZIGZAG: avanza hacia adelante y oscila lateralmente con seno
        // el vector Lateral es perpendicular a la DireccionBase
        // y FMath::Sin genera la oscilacion de lado a lado
        FVector Lateral = FVector(-DireccionBase.Y, DireccionBase.X, 0.0f);
        float   Oscilacion = FMath::Sin(TiempoZigzag) * 300.0f * DeltaTime;
        FVector NuevaUbicacion = UbicacionActual
            + (DireccionBase * Velocidad * DeltaTime)
            + (Lateral * Oscilacion);
        SetActorLocation(NuevaUbicacion);
    }
    else if (TipoMovimiento == 1)
    {
        // CIRCULAR: usa Cos y Sin para calcular la posicion en un circulo
        // el radio es 300 y el centro es la PosicionInicial donde aparecio
        float Radio = 300.0f;
        float NuevaX = PosicionInicial.X + Radio * FMath::Cos(TiempoZigzag);
        float NuevaY = PosicionInicial.Y + Radio * FMath::Sin(TiempoZigzag);
        SetActorLocation(FVector(NuevaX, NuevaY, UbicacionActual.Z));
    }
    else
    {
        // ALEATORIO: cuando el seno supera 0.9 cambia de direccion sola
        // hace que el cambio sea suave y no tan brusco
        if (FMath::Sin(TiempoZigzag * 0.5f) > 0.9f)
        {
            DireccionBase = FVector(
                FMath::RandRange(-1.0f, 1.0f),
                FMath::RandRange(-1.0f, 1.0f),
                0.0f).GetSafeNormal();
        }
        SetActorLocation(UbicacionActual + DireccionBase * Velocidad * DeltaTime);
    }

    // Si se aleja mas de 800 unidades del inicio invierte la direccion
    // para que no se vaya demasiado lejos del escenario
    if (FVector::Dist(UbicacionActual, PosicionInicial) > 800.0f)
        DireccionBase = (PosicionInicial - UbicacionActual).GetSafeNormal();
}

// Mueve la nave en linea recta hacia su posicion en la formacion
// cuando llega se queda quieta esperando que el GameMode la libere
void ANave::MoverHaciaFormacion(float DeltaTime)
{
    FVector UbicacionActual = GetActorLocation();
    float   Distancia = FVector::Dist(UbicacionActual, PosicionFormacion);

    if (Distancia > Tolerancia)
    {
        FVector Direccion = (PosicionFormacion - UbicacionActual).GetSafeNormal();
        FVector NuevaUbicacion = UbicacionActual + (Direccion * Velocidad * DeltaTime);
        SetActorLocation(NuevaUbicacion);
    }
}

// El GameMode llama esto cuando es hora de formar
// guarda el destino y activa el modo formacion
void ANave::ActivarFormacion(FVector PosicionDestino)
{
    PosicionFormacion = PosicionDestino;
    bEnFormacion = true;
}

// El GameMode llama esto cuando terminaron los 5 segundos formadas
// con solo poner bEnFormacion en false retoma su movimiento donde lo dejo
void ANave::DesactivarFormacion()
{
    bEnFormacion = false;
}
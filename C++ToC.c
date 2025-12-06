#include <stdio.h>
#include <stdlib.h> 

typedef struct Car Car;

typedef struct VehicleVTable {
    void (*accelerate)();
    void(*brake)();
} VehicleVTable;

typedef struct Vehicle {
    VehicleVTable* vptr;
} Vehicle;

struct Car {
    Vehicle base;
};

void startEngine() {
    printf("Engine started!\n");
}

void car_accelerate(){
    printf("Car : Pressing gas pedal...\n");
}

void car_brake(){
    printf("Car : Applying brakes...\n");
}

VehicleVTable CarVTable = {
    .accelerate = car_accelerate, .brake = car_brake
};

Car* Car_new() {
    Car* newCar = (Car*)malloc(sizeof(Car));
    if (newCar == NULL){
        return NULL;
    }
    newCar->base.vptr = &CarVTable;
    return newCar;
}

void Car_delete (Car* car) {
    free(car);
}

int main(){
    Vehicle* myCar = (Vehicle*)Car_new();
    if(myCar == NULL) {
        return 1;
    }
    startEngine();
    myCar->vptr->accelerate();
    myCar->vptr->brake();
    Car_delete((Car*)myCar);
    return 0;
}
#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {
    // Base case
    if (fuel <= 0) {
        printf("Mission failed! Fuel exhausted at Planet %d.\n", planet);
        return;
    }
    if (planet > totalPlanets) {
        printf("Mission successful! Spacecraft completed the journey.\n");
        return;
    }
    // Fuel consumption at each planet
    fuel = fuel - consumption;
    fuel = fuel + recharge;
    // Solar recharge after every 4th planet
    if (planet % 4 == 0) {
        fuel = fuel + solarBonus;
    }

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
    calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main() {
    int initialFuel, consumption, recharge, solarBonus, totalPlanets;

    consumption = 15;
    recharge = 5;
    solarBonus = 20;
    
    printf("Starting Space Mission Simulation...\n");
    printf("Enter initial fuel amount:");
    scanf("%d",&initialFuel);
    printf("Enter no. of planets to visit:");
    scanf("%d",&totalPlanets);
    calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets);

    return 0;
}


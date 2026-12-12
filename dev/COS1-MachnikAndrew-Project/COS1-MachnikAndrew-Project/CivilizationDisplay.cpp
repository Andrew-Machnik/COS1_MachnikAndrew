#include "CivilizationDisplay.h"
#include "Civilization.h"
#include "World.h"
#include <iomanip>
#include <iostream>
#include <sstream>

// Display civilization stats
void CivilizationDisplay::Display(
    const Civilization& civilization)
{
    // Civilization statistics
    const std::string& name = civilization.name;
    int population =
        civilization.populationSystem.GetPopulation();

    int previousPopulation =
        civilization.populationSystem.GetPreviousPopulation();

    const ResourceSystem& resources = civilization.resources;
    const ConstructionSystem& construction = civilization.construction;

    // Calculate changes since last turn
    int populationChange = population - previousPopulation;

    int foodChange =
        resources.GetFood() - resources.GetPreviousFood();

    int woodChange =
        resources.GetWood() - resources.GetPreviousWood();

    int stoneChange =
        resources.GetStone() - resources.GetPreviousStone();

    std::cout << "\n--- " << name << " ---\n";

    std::cout << std::left << std::setw(15)
        << "Population:" << population
        << " (" << std::showpos << populationChange
        << std::noshowpos << ")\n";

    std::cout << std::left << std::setw(15)
        << "Food:" << resources.GetFood()
        << " (" << std::showpos << foodChange
        << std::noshowpos << ")\n";

    std::cout << std::left << std::setw(15)
        << "Wood:" << resources.GetWood()
        << " (" << std::showpos << woodChange
        << std::noshowpos << ")\n";

    std::cout << std::left << std::setw(15)
        << "Stone:" << resources.GetStone()
        << " (" << std::showpos << stoneChange
        << std::noshowpos << ")\n";

    std::cout << std::left << std::setw(15)
        << "Houses: " << construction.GetHouses() << '\n';

    std::cout << std::left << std::setw(15)
        << "Housing: " << population
        << "/" << construction.GetHousingCapacity() << '\n';

    std::cout << std::left << std::setw(15)
        << "Farms:" << construction.GetFarms() << '\n';

    std::cout << std::left << std::setw(15)
        << "Lumber Mills:" << construction.GetLumberMills() << '\n';

    std::cout << std::left << std::setw(15)
        << "Quarries:" << construction.GetQuarries() << '\n';

    std::cout << std::left << std::setw(15)
        << "Warehouses:" << construction.GetWarehouses() << '\n';

    std::cout << "\n--- RESOURCE STORAGE ---\n";

    std::cout << std::left << std::setw(15)
        << "Food" << resources.GetFood()
        << "/" << resources.GetFoodCapacity() << '\n';

    std::cout << std::left << std::setw(15)
        << "Wood:" << resources.GetWood()
        << "/" << resources.GetWoodCapacity() << '\n';

    std::cout << std::left << std::setw(15)
        << "Stone:" << resources.GetStone()
        << "/" << resources.GetStoneCapacity() << '\n';

    std::cout << std::left << std::setw(15)
        << "Construction:"
        << (construction.IsConstructionActive() ? "Active" : "None")
        << '\n';

    std::cout << std::right;
}

// Display civilization comparison
void CivilizationDisplay::DisplayComparison(
    const Civilization& civilization,
    const Civilization& enemy,
    const World& world)
{
    // Civilization statistics
    const std::string& name = civilization.name;
    int ownerID = civilization.ownerID;
    int population =
        civilization.populationSystem.GetPopulation();

    int previousPopulation =
        civilization.populationSystem.GetPreviousPopulation();

    const ResourceSystem& resources = civilization.resources;
    const ConstructionSystem& construction = civilization.construction;
    const Military& military = civilization.military;

    // Format statistics | capacity | turn change
    auto formatStat = [](int amount, int capacity, int previous)
        {
            std::ostringstream output;

            output << amount << "/" << capacity
                << " (" << std::showpos << amount - previous << ")";

            return output.str();
        };

    // Display comparison rows
    auto displayRow = [](const std::string& label,
        const std::string& playerValue,
        const std::string& enemyValue)
        {
            std::cout << std::left << std::setw(17) << label
                << std::setw(24) << playerValue << enemyValue << '\n';
        };

    // Civilization headings
    std::cout << "\n";

    displayRow("STATISTICS", name, enemy.name);

    std::cout << std::string(65, '-') << '\n';

    // Population & housing
    displayRow("Population:",
        formatStat(
            population,
            construction.GetHousingCapacity(),
            previousPopulation),
        formatStat(
            enemy.populationSystem.GetPopulation(),
            enemy.construction.GetHousingCapacity(),
            enemy.populationSystem.GetPreviousPopulation()));

    // Military statistics
    displayRow("Military Units:",
        std::to_string(military.GetUnits()),
        std::to_string(enemy.military.GetUnits()));

    // Resources & storage
    displayRow("Food:",
        formatStat(
            resources.GetFood(),
            resources.GetFoodCapacity(),
            resources.GetPreviousFood()),
        formatStat(
            enemy.resources.GetFood(),
            enemy.resources.GetFoodCapacity(),
            enemy.resources.GetPreviousFood()));

    displayRow("Wood:",
        formatStat(
            resources.GetWood(),
            resources.GetWoodCapacity(),
            resources.GetPreviousWood()),
        formatStat(
            enemy.resources.GetWood(),
            enemy.resources.GetWoodCapacity(),
            enemy.resources.GetPreviousWood()));

    displayRow("Stone:",
        formatStat(
            resources.GetStone(),
            resources.GetStoneCapacity(),
            resources.GetPreviousStone()),
        formatStat(
            enemy.resources.GetStone(),
            enemy.resources.GetStoneCapacity(),
            enemy.resources.GetPreviousStone()));

    // Territory
    displayRow("Territory:",
        std::to_string(world.CountTerritory(ownerID)),
        std::to_string(world.CountTerritory(enemy.ownerID)));

    // Buildings
    displayRow("Houses:",
        std::to_string(construction.GetHouses()),
        std::to_string(enemy.construction.GetHouses()));

    displayRow("Farms:",
        std::to_string(construction.GetFarms()),
        std::to_string(enemy.construction.GetFarms()));

    displayRow("Lumber Mills:",
        std::to_string(construction.GetLumberMills()),
        std::to_string(enemy.construction.GetLumberMills()));

    displayRow("Quarries:",
        std::to_string(construction.GetQuarries()),
        std::to_string(enemy.construction.GetQuarries()));

    displayRow("Warehouses:",
        std::to_string(construction.GetWarehouses()),
        std::to_string(enemy.construction.GetWarehouses()));

    displayRow("Barracks:",
        std::to_string(military.GetBarracks()),
        std::to_string(enemy.military.GetBarracks()));

    // Construction status
    displayRow("Construction:",
        construction.IsConstructionActive() ? "Active" : "None",
        enemy.construction.IsConstructionActive() ? "Active" : "None");

    displayRow("Military Build:",
        military.IsConstructionActive() ? "Active" : "None",
        enemy.military.IsConstructionActive() ? "Active" : "None");

    std::cout << std::right;
}

// Display turn events
void CivilizationDisplay::DisplayEvents(
    const Civilization& civilization)
{
    const std::string& name = civilization.name;
    const std::vector<std::string>& turnEvents = civilization.turnEvents;

    std::cout << "\n---" << name << " TURN EVENTS ---\n";

    if (turnEvents.empty())
    {
        std::cout << "No events this turn.\n";
        return;
    }

    for (const std::string& event : turnEvents)
    {
        std::cout << "- " << event << '\n';
    }
}

// Display compact turn events
void CivilizationDisplay::DisplayCompactEvents(
    const Civilization& civilization)
{
    const std::string& name = civilization.name;
    const std::vector<std::string>& turnEvents = civilization.turnEvents;

    std::cout << name << ":\n";

    if (turnEvents.empty())
    {
        std::cout << " No events.\n";
        return;
    }

    // Limit displayed events
    int displayedEvents = 0;
    const int maximumEvents = 2;

    for (const std::string& event : turnEvents)
    {
        if (displayedEvents >= maximumEvents)
            break;

        std::cout << " - " << event << '\n';

        displayedEvents++;
    }

    // Display remaining event count
    if (turnEvents.size() > maximumEvents)
    {
        std::cout << " + "
            << turnEvents.size() - maximumEvents
            << " more event(s).\n";
    }
}
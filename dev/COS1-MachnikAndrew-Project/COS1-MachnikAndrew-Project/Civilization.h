#pragma once
#include "ConstructionSystem.h"
#include "Military.h"
#include "PopulationSystem.h"
#include "ResourceSystem.h"
#include "World.h"
#include <string>
#include <vector>

class CivilizationDisplay;

// Civilization Class
class Civilization
{
	// Display access
	friend class CivilizationDisplay;

private:
	// Civilization identity
	int ownerID;
	std::string name;

	// Population system
	PopulationSystem populationSystem;

	// Resource system
	ResourceSystem resources;

	// Construction System
	ConstructionSystem construction;

	// Military system
	Military military;

	// Turn events
	std::vector<std::string> turnEvents;

	// Civilization development
	void RecordTurnStatistics();

public:
	Civilization(int id, const std::string& civilizationName);
	
	//Civilization identity
	int GetOwnerID() const;
	const std::string& GetName() const;
	int GetPopulation() const;

	void Reset();
	void Update(World& world);
	void Display() const;

	void DisplayEvents() const;
	
	void DisplayComparison(const Civilization& enemy,
		const World& world) const;

	void DisplayCompactEvents() const;

	// Player intervention
	void RequestConstruction(Building building);

	// Military construction
	bool CanBuildBarracks() const;
	bool BuildBarracks(World& world);
	void ManageMilitary(World& world);

	// Military combat access
	int GetMilitaryUnits() const;
	int GetBarracks() const;
	void RemoveMilitaryUnits(int amount);

	// Territorial conquest
	void SynchronizeTerritory(const World& world);

	// World event effects
	void ModifyPopulation(int amount);
	void ModifyFood(int amount);
	void ModifyWood(int amount);
	void ModifyStone(int amount);
	void AddTurnEvent(const std::string& event);
};
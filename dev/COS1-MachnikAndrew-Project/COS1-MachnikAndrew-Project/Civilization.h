#pragma once
#include "World.h"
#include <string>
#include <vector>

// Civilization Class
class Civilization
{
private:
	// Civilization identity
	int ownerID;
	std::string name;

	// Civilization statistics
	int population;
	int food;
	int wood;
	int stone;

	// Houseing statistics
	int houses;
	int housingCapacity;
	bool constructionActive;

	// Resource building statistics
	int farms;
	int lumberMills;
	int quarries;
	int warehouses;

	// Resource storage capacity
	int foodCapacity;
	int woodCapacity;
	int stoneCapacity;
	
	// Previous turn
	int previousPopulation;
	int previousFood;
	int previousWood;
	int previousStone;

	// Turn events
std::vector<std::string> turnEvents;

public:
	Civilization(int id, const std::string& civilizationName);
	//Civilization identity
	int GetOwnerID() const;
	const std::string& GetName() const;

	void Reset();
	void Update(World& world);
	void Display() const;

	void DisplayEvents() const;
	
	void DisplayComparison(const Civilization& enemy,
		const World& world) const;

	void DisplayCompactEvents() const;

	// World event effects
	void ModifyPopulation(int amount);
	void ModifyFood(int amount);
	void ModifyWood(int amount);
	void ModifyStone(int amount);
	void AddTurnEvent(const std::string& event);
};
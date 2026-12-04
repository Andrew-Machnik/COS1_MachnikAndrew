#pragma once
#include "World.h"
#include <string>
#include <vector>

// Civilization Class
class Civilization
{
private:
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
	Civilization();

	void Reset();
	void Update(World& world);
	void Display() const;

	void DisplayEvents() const;

	// World event effects
	void ModifyPopulation(int amount);
	void ModifyFood(int amount);
	void ModifyWood(int amount);
	void ModifyStone(int amount);
	void AddTurnEvent(const std::string& event);
};
#include "WorldEvent.h"
#include "Civilization.h"

// Event names
std::string Drought::GetName() const
{
	return "Drought";
}

std::string Wildfire::GetName() const
{
	return "Wildfire";
}

std::string Earthquake::GetName() const
{
	return "Earthquake";
}

// Drought effects
void Drought::Apply(Civilization& civilization) const
{
	civilization.ModifyFood(-25);
	civilization.AddTurnEvent("A drought has reduced food supplies.");
}

// Wildfire effects
void Wildfire::Apply(Civilization& civilization) const
{
	civilization.ModifyWood(-20);
	civilization.AddTurnEvent("A wildfire has reduced wood supplies.");
}

// Earthquake effects
void Earthquake::Apply(Civilization& civilization) const
{
	civilization.ModifyPopulation(-2);
	civilization.ModifyWood(-15);
	civilization.ModifyStone(-15);
	civilization.AddTurnEvent("An earthquake has damaged the civilization.");
}
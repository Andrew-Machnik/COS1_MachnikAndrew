#pragma once
#include <string>

class Civilization;

// World event base class
class WorldEvent
{
public:
	virtual ~WorldEvent() = default;

	virtual std::string GetName() const = 0;
	virtual void Apply(Civilization& civilization) const = 0;
};

// Drought event
class Drought : public WorldEvent
{
public: std::string GetName() const override;
	  void Apply(Civilization& civilization) const override;
};

// Wildfire event
class Wildfire : public WorldEvent
{
public:
	std::string GetName() const override;
	void Apply(Civilization& civilization) const override;
};

// Earthquake event
class Earthquake : public WorldEvent
{
public:
	std::string GetName() const override;
	void Apply(Civilization& civilization) const override;
};
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <nlohmann/json.hpp>

// What moment of a key (or a chord) fires the bind.
// Several flags can be combined: "press + release".
enum TriggerFlags : unsigned
{
	TriggerNone    = 0,
	TriggerPress   = 1,   // at the moment the key goes down
	TriggerHold    = 2,   // every frame while the key is held
	TriggerRelease = 4    // at the moment the key goes up (= full click)
};

struct Bind
{
	std::vector<int> Keys;

	std::string Trigger = "press";           // text from JSON

	unsigned TriggerMask = TriggerPress;     // Trigger parsed once at load

	std::vector<std::string> Action;
};

class BindManager {

public:

	BindManager();

	bool LoadBinds(const nlohmann::json& binds);

	const std::unordered_map<std::string, std::vector<Bind>>& GetBinds() const;

private:

	std::unordered_map<std::string, std::vector<Bind>> m_binds; // Category, bind

	int NO_KEY;
	int INVALID_KEY;
	
};

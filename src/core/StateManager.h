#pragma once

#include <vector>
#include <nlohmann/json.hpp>

class StateManager {

public:

	StateManager();

	bool HaveState(const std::string& state);

	bool SetState(const std::string& path, const nlohmann::json& value);

	void SwitchState(const std::string& state);

	const nlohmann::json& GetState(const std::string& path) const;

	bool Load(const nlohmann::json& states);

private:

	int GetStateIndex(const std::string& state) const;

	std::vector<nlohmann::json> m_StatesConfig;
};
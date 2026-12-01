#pragma once

#include <vector>
#include <string>

#include <nlohmann/json.hpp>

class UIDataManager 
{

public:

	UIDataManager();

	void AddUIConfig(const nlohmann::json& config);

	void AddUIType(const std::string& type);

	bool Remove(const int& id);

	void Clear();

	const std::vector<nlohmann::json>& GetConfigs() const;

	const std::vector<std::string>& GetUITypesList() const;

private:

	int GetConfigIndexByID(int id);

	std::vector<nlohmann::json> m_UIConfigs;

	std::vector<std::string> m_UITypesList;
};
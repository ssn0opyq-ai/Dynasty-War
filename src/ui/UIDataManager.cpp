#include "UIDataManager.h"

UIDataManager::UIDataManager()
{
}

void UIDataManager::AddUIConfig(const nlohmann::json& config)
{
	if (!config.is_object())
		return;

	m_UIConfigs.push_back(config);
}

void UIDataManager::AddUIType(const std::string& type)
{
	if (type.empty())
		return;

	for (const auto& t : m_UITypesList)
		if (t == type)
			return;

	m_UITypesList.push_back(type);
}

bool UIDataManager::Remove(const int& id)
{
	int index = GetConfigIndexByID(id);

	if (index < 0)
		return false;

	m_UIConfigs.erase(m_UIConfigs.begin() + index);

	return true;
}

void UIDataManager::Clear()
{
	m_UIConfigs.clear();
	m_UITypesList.clear();
}

const std::vector<nlohmann::json>& UIDataManager::GetConfigs() const
{
	return m_UIConfigs;
}

const std::vector<std::string>& UIDataManager::GetUITypesList() const
{
	return m_UITypesList;
}

int UIDataManager::GetConfigIndexByID(int id)
{
	int i = 0;

	for (const auto& config : m_UIConfigs) {
		if (config.contains("id") && config["id"].get<int>() == id)
			return i;

		i++;
	}

	return -1;
}

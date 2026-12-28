#pragma once

#include <string>

using namespace std;

class PProjectManager
{
public:
	static PProjectManager& GetInstance();

	//Borro operandos que no quiero que se usen (cast, =)
	PProjectManager(const PProjectManager&) = delete;
	PProjectManager& operator=(const PProjectManager&) = delete;

	bool RebuildGame();

	string AddEntity(string entityName);

private:
	PProjectManager() = default;
	~PProjectManager() = default;

	bool AddEntityToProjectFiles(const string& entityName);
	bool AddProjectFile(const string& projectPath, const string& tag, const string& entity, const string& filter = "");
};
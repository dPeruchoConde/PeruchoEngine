#include "PProjectManager.h"
#include "PLoader.h"
#include "PSceneManager.h"
#include "PEngine.h"
#include "PRegistry.h"
#include "PGameBuilder.h"
#include "PEditor.h"
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

PProjectManager& PProjectManager::GetInstance() {
	static PProjectManager Instance;
	return Instance;
}

bool PProjectManager::RebuildGame() {
	//Guardo la escena y descargo las entidades y la dll
	PSceneManager::GetInstance().SaveScene("temp");

	PEngine::GetInstance().ClearEntities();
	PRegistry::GetInstance().ClearRegistry();

	PLoader::GetInstance().UnloadModule();

	//Compilo la dll
	if (!PGameBuilder::BuildGame()) 
	{
		PLoader::GetInstance().LoadModule("PGame.dll");
		PSceneManager::GetInstance().LoadScene("temp");
		PEditor::GetInstance().BuildEnded();
		return false;
	}

	//Recargo la dll y la escena
	if (!PLoader::GetInstance().LoadModule("PGame.dll")) 
	{
		PSceneManager::GetInstance().LoadScene("temp");
		PEditor::GetInstance().BuildEnded();
		return false;
	}

	PSceneManager::GetInstance().LoadScene("temp");

	PEditor::GetInstance().BuildEnded();

	return true;
}

string PProjectManager::AddEntity(string entityName) {
	string replaceEntityText = "{{CLASS_NAME}}";
	string hDirectoryPath = string(SOLUTION_DIR) + "PGame/Entities/" + entityName + ".h";
	string cppDirectoryPath = string(SOLUTION_DIR) + "PGame/Entities/" + entityName + ".cpp";
	string hTemplatePath = string(SOLUTION_DIR) + "PeruchoEditor/Entity.h.template";
	string cppTemplatePath = string(SOLUTION_DIR) + "PeruchoEditor/Entity.cpp.template";
	string pGamePath = string(SOLUTION_DIR) + "PGame/PGame.vcxproj";

	if (fs::exists(hDirectoryPath) || fs::exists(cppDirectoryPath))
	{
		return "There is alredy an existing entity with that name";
	}

	std::ifstream hFile(hTemplatePath);
	if (!hFile) 
	{
		return "Couldn't find the entities templates";
	}
	string hFileContent((std::istreambuf_iterator<char>(hFile)), std::istreambuf_iterator<char>());
	hFile.close();

	size_t classPos = 0;
	while ((classPos = hFileContent.find(replaceEntityText, classPos)) != std::string::npos)
	{
		hFileContent.replace(classPos, replaceEntityText.length(), entityName);
		classPos += entityName.length();
	}

	std::ifstream cppFile(cppTemplatePath);
	if (!cppFile) 
	{
		return "Couldn't find the entities templates";
	}
	string cppFileContent((std::istreambuf_iterator<char>(cppFile)), std::istreambuf_iterator<char>());
	cppFile.close();

	classPos = 0;
	while ((classPos = cppFileContent.find(replaceEntityText, classPos)) != std::string::npos)
	{
		cppFileContent.replace(classPos, replaceEntityText.length(), entityName);
		classPos += entityName.length();
	}

	std::ofstream header(hDirectoryPath);
	std::ofstream source(cppDirectoryPath);

	if (!header || !source) 
	{
		return "Couldn't create the files";
	}

	header << hFileContent;
	source << cppFileContent;

	if (!header.good() || !source.good()) 
	{
		fs::remove(hDirectoryPath);
		fs::remove(cppDirectoryPath);
		return "Couldn't create the files";
	}

	string addFilesCommand = "powershell -NoProfile -ExecutionPolicy Bypass -File " + string(SOLUTION_DIR) + "PeruchoEditor/PGameReload.ps1 " +
		+ "\"" + hDirectoryPath + "\" \"" + cppDirectoryPath + "\"";

	if (system(addFilesCommand.c_str())!= 0 && !AddEntityToProjectFiles(entityName))
	{
		return "Couldn't register the new entities";
	}

	return "";
}

bool PProjectManager::AddEntityToProjectFiles(const string& entityName)
{
	string projectPath = string(SOLUTION_DIR) + "PGame/PGame.vcxproj";
	string filtersPath = string(SOLUTION_DIR) + "PGame/PGame.vcxproj.filters";
	string header = "Entities\\" + entityName + ".h";
	string source = "Entities\\" + entityName + ".cpp";

	if (!AddProjectFile(projectPath, "ClInclude", header))
	{
		return false;
	}
	if (!AddProjectFile(projectPath, "ClCompile", source))
	{
		return false;
	}

	if (!AddProjectFile(filtersPath, "ClInclude", header, "Header Files"))
	{
		return false;
	}
	if (!AddProjectFile(filtersPath, "ClCompile", source, "Source Files")) 
	{
		return false;
	}

	return true;
}

bool PProjectManager::AddProjectFile(const string& projectPath, const string& tag, const string& entity, const string& filter)
{
	std::ifstream projectile(projectPath);
	if (!projectile)
	{
		return false;
	}

	string projectContent((std::istreambuf_iterator<char>(projectile)), std::istreambuf_iterator<char>());
	projectile.close();
	if (projectContent.find(tag + " Include=\"" + entity + "\"") != string::npos)
	{
		return true;
	}

	size_t itemPos = projectContent.find("<" + tag + " Include=");
	if (itemPos == string::npos)
	{
		return false;
	}

	size_t groupEnd = projectContent.find("</ItemGroup>", itemPos);
	if (groupEnd == string::npos)
	{
		return false;
	}

	string entityContent = "";
	if (!filter.empty())
	{
		entityContent += "\t\t<" + tag + " Include=\"" + entity + "\">\n \t\t\t<Filter>" + filter + "</Filter>\n \t\t</" + tag + ">\n";
	}
	else 
	{
		entityContent += "\t\t<" + tag + " Include=\"" + entity + "\" />\n";
	}
	projectContent.insert(groupEnd, entityContent);

	std::ofstream output(projectPath, std::ios::trunc);
	if (!output)
	{
		return false;
	}

	output << projectContent;

	return output.good();
}
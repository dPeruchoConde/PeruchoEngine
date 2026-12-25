#include "PProjectManager.h"
#include "PLoader.h"
#include "PSceneManager.h"
#include "PEngine.h"
#include "PRegistry.h"
#include "PGameBuilder.h"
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
	if (!PGameBuilder::BuildGame()) {
		return false;
	}

	//Recargo la dll y la escena
	if (!PLoader::GetInstance().LoadModule("PGame.dll")) {
		return false;
	}

	PSceneManager::GetInstance().LoadScene("temp");

	return true;
}

string PProjectManager::AddEntity(string entityName) {
	string hEntityText = "<!--Entities.h-->";
	string cppEntityText = "<!--Entities.cpp-->";
	string replaceEntityText = "{{CLASS_NAME}}";
	string hDirectoryPath = string(SOLUTION_DIR) + "PGame/Entities/" + entityName + ".h";
	string cppDirectoryPath = string(SOLUTION_DIR) + "PGame/Entities/" + entityName + ".cpp";
	string hTemplatePath = string(SOLUTION_DIR) + "PeruchoEditor/Entity.h.template";
	string cppTemplatePath = string(SOLUTION_DIR) + "PeruchoEditor/Entity.cpp.template";
	string vcxprojPath = string(SOLUTION_DIR) + "PGame/PGame.vcxproj";

	std::ifstream hFile(hTemplatePath);
	if (!hFile) {
		return "Error al encontrar las plantillas de las entidades";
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
	if (!cppFile) {
		return "Error al encontrar las plantillas de las entidades";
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

	if (!header || !source) {
		return "Error al encontrar ficheros";
	}

	header << hFileContent;
	source << cppFileContent;

	if (!header.good() || !source.good()) {
		fs::remove(hDirectoryPath);
		fs::remove(cppDirectoryPath);
		return "Error en la creación de ficheros";
	}

	return "";
}
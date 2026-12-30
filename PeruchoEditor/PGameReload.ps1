param([string]$Header, [string]$Source)
$ErrorActionPreference = "Stop"

$dte = $null
foreach ($vsVersion in "17.0", "18.0") # Se prueba con las versiones del visual studio 2022 y 2026
{
    try 
    { 
        $dte = [Runtime.InteropServices.Marshal]::GetActiveObject("VisualStudio.DTE.$vsVersion"); 
        break 
    }
    catch 
    { 
        "DTE ${vsVersion}: $($_.Exception.Message)"
    }
}
if (-not $dte) 
{ 
    throw "No se encuentra Visual Studio" 
}

# Se obtinene el proyecto del juego y se añaden los nuevos ficheros para que aparezcan en el explorador de soluciones
$project = $dte.Solution.Projects | Where-Object { $_.Name -eq "PGame" }
$vc = $project.Object
$vc.Filters.Item("Header Files").AddFile($Header) | Out-Null
$vc.Filters.Item("Source Files").AddFile($Source) | Out-Null
$project.Save()
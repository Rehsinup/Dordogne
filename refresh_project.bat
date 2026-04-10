@echo off
setlocal enabledelayedexpansion

REM Script pour supprimer des dossiers et fichiers spécifiques

REM Liste des extensions des fichiers à supprimer
set "extensions=.pdb .vcxproj .sln .sndbs .vsconfig .user"

REM Liste des dossiers à supprimer (chemins relatifs à partir du répertoire où se trouve le script)
set folders=("Saved" "Intermediate" "DerivedDataCache" "FileOpenOrder" "obj" "Binaries" ".vs" ".idea" "Build")

REM Liste des Plugins dont on souhaite conserver leurs Binaries
set exclude_plugins=("DLSS","CommonMaps","VRExpansionPlugin")

REM Chemin du dossier Plugins à partir de l'emplacement du script .bat
set "plugins_folder=%~dp0Plugins"

REM Récupère le chemin du dossier où se trouve ce script .bat
set "dossier=%~dp0"
    
REM Parcours des plugins dans le dossier Plugins
for /D %%P in ("%plugins_folder%\*") do (
    
    set "exclude=false"
    
    REM Pour check si ce Plugin doit conserver son dossier Binaries
    for %%E in %exclude_plugins% do (
       if /I "!exclude!"=="false" (
            set "path_to_compare=%~dp0Plugins\%%~nE"
            if /I "%%P"=="!path_to_compare!" (
                echo Plugin %%E exclus pour le dossier Binaries
                set "exclude=true"
            )
        )
    )

    REM Supprime les dossiers spécifiés dans la liste folders des plugins
    for %%F in %folders% do (
        if exist "%%P\%%F" (
            if /I %%F == "Binaries" (
                if /I "!exclude!"=="false" (
                    echo Suppression du dossier "%%P\%%F"
                    rd /S /Q "%%P\%%F"
                )
            ) else (
                echo Suppression du dossier "%%P\%%F"
                rd /S /Q "%%P\%%F"
            )
        )
    )
)

REM Supprime tous les fichiers avec les extensions spécifiées à la racine du .bat
for %%f in (%extensions%) do (
    del /Q "!dossier!\*%%f" 2>nul
)

REM Supprime les dossiers spécifiées à la racine du .bat
for /d %%f in %folders% do (
    if exist "%%f" (
        echo Suppression du dossier : %%f...
        rmdir /s /q "%%f"
    )
)

pause

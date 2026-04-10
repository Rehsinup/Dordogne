@echo off
:: Définit P4IGNORE de façon permanente vers le fichier p4ignore.txt situé dans le même dossier que ce .bat
setx P4IGNORE ".p4ignore"

echo P4IGNORE défini de façon permanente sur : .p4ignore
echo Relance ta session CMD pour que la variable soit prise en compte.
pause

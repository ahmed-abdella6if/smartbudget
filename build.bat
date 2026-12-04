@echo off
rem Builds SmartBudget.exe with g++ (MinGW). Run it inside the SmartBudget folder.
windres SmartBudget.rc -O coff -o SmartBudget.res
g++ -std=c++17 -O2 -Iinclude main.cpp src/*.cpp SmartBudget.res -o SmartBudget.exe -mwindows -static -lcomctl32
if %errorlevel%==0 (echo Build OK - run SmartBudget.exe) else (echo Build FAILED)

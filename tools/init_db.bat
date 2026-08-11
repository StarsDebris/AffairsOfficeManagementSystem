@echo off
REM ============================================================
REM Student Duty System - Database Initializer
REM
REM Usage (double-click): create database / tables / test data
REM   init_db.bat           - create if missing (idempotent, safe to rerun)
REM   init_db.bat reset     - DROP the database first, then recreate
REM
REM You will be asked for your MySQL root password once (or twice in reset mode).
REM ============================================================

setlocal
set ROOT=%~dp0..

if /i "%~1"=="reset" (
    echo.
    echo RESET MODE: dropping database duty_scheduler ...
    echo WARNING: ALL DATA will be deleted, including students,
    echo courses, assignments and audit logs!
    echo.
    mysql -u root -p -e "DROP DATABASE IF EXISTS duty_scheduler;"
    if errorlevel 1 goto :fail
    echo Database dropped. Recreating from scratch...
    echo.
)

echo Creating database duty_scheduler, tables and test data...
echo You will be asked for your MySQL root password.
echo.

REM Pipe all three scripts into ONE mysql session so the password is asked only once.
type "%ROOT%\sql\01_create_database.sql" "%ROOT%\sql\02_create_tables.sql" "%ROOT%\sql\03_init_data.sql" | mysql -u root -p --default-character-set=utf8mb4
if errorlevel 1 goto :fail

echo.
echo ============================================================
echo  Done! Default login: admin / 123456
echo  Remember to set your MySQL password in config.ini
echo ============================================================
echo.
pause
exit /b 0

:fail
echo.
echo Something went wrong. Please check:
echo   1. MySQL is installed and the service is running
echo   2. The password you typed is correct
echo.
pause
exit /b 1

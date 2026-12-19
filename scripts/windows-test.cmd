@echo off
setlocal
if "%~1"=="" exit /b 2
pushd "%~1" || exit /b 2
ver
call :test game_test.exe || goto fail
call :test controls_test.exe || goto fail
call :test matematik.exe --engine-version || goto fail
call :test display_test.exe || goto fail
call :test matematik.exe --smoke || goto fail
echo PASS
popd
exit /b 0

:test
echo ^> %*
%*
exit /b %errorlevel%

:fail
echo FAIL
popd
exit /b 1

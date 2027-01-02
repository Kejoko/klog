@echo off
setlocal enabledelayedexpansion

REM ####################################################################################################################
REM This script is intended to be run from within the build directory                                                  #
REM such that the tests are located ./bin/ut and ./bin/ft                                                              #
REM                                                                                                                    #
REM This batch script was modeled after the run_all_tests.sh script                                                    #
REM ####################################################################################################################

REM Capture the ESC character into %ESC% so we can save it into variables
for /F "tokens=1,2 delims=#" %%a in ('"prompt #$H#$E# & echo on & for %%b in (1) do rem"') do set "ESC=%%b"

REM Color codes for our printing later
set "FGRED=%ESC%[31m"
set "FGGREEN=%ESC%[32m"
set "FGYELLOW=%ESC%[33m"
set "FGMAGENTA=%ESC%[35m"
REM This NORMAL "color" resets all attributes
set "NORMAL=%ESC%[0m"

REM ------------------------------------------------------------------------------------------------------------------ #
REM Get CL argument for whether or not we should pre-document the executable we are about to run                       #
REM ------------------------------------------------------------------------------------------------------------------ #

REM Default of false
set "should_pre_print=0"

REM Check for boolean flag -v (or /v) for getting our verbose should_pre_print variable
REM @todo Error out if we get an argument that is not -v
if /i "%~1"=="-v" (
    set "should_pre_print=1"
    shift
)
REM Forcing this to true for now
REM set "should_pre_print=1"

REM ------------------------------------------------------------------------------------------------------------------ #
REM Error and success messages, need the pre print flag for spacing                                                    #
REM ------------------------------------------------------------------------------------------------------------------ #

set "P_EF=%FGRED%PASSED (should fail)%NORMAL%"
set "ME_EF=%FGYELLOW%MEMERR (should fail)%NORMAL%"
set "F_EF=%NORMAL%failed (should fail)%NORMAL%"
set "P_EP=%NORMAL%passed (should pass)%NORMAL%"
set "ME_EP=%FGYELLOW%MEMERR (should pass)%NORMAL%"
set "F_EP=%FGRED%FAILED (should pass)%NORMAL%"
set "SF_EP=%FGRED%SEGFLT (should pass)%NORMAL%"

REM Introduce additional spacing if we are pre printing, so the parenthese string occurs after the executing word
if "%should_pre_print%"=="1" (
    set "P_EF=%FGRED%PASSED      (should fail)%NORMAL%"
    set "ME_EF=%FGYELLOW%MEMERR      (should fail)%NORMAL%"
    set "F_EF=%NORMAL%failed      (should fail)%NORMAL%"
    set "P_EP=%NORMAL%passed      (should pass)%NORMAL%"
    set "ME_EP=%FGYELLOW%MEMERR      (should pass)%NORMAL%"
    set "F_EP=%FGRED%FAILED      (should pass)%NORMAL%"
    set "SF_EP=%FGRED%SEGFLT      (should pass)%NORMAL%"
)

REM ------------------------------------------------------------------------------------------------------------------ #
REM Where we actually store the results (initialize an empty list)                                                     #
REM ------------------------------------------------------------------------------------------------------------------ #

set "failed_commands="
set "failed_commands_count=0"

REM ------------------------------------------------------------------------------------------------------------------ #
REM Determine which tests should fail, and for which tests we should ignore the valgrind information                   #
REM ------------------------------------------------------------------------------------------------------------------ #

REM Get list of all tests which are expected to fail
set "expected_failure_list="
set "expected_failure_list_file=tests_expected_failure_list.txt"
for /f "usebackq delims=" %%A in ("%expected_failure_list_file%") do (
    set "expected_failure_list=!expected_failure_list! %%A"
)

REM Get list of all tests which should ignore memory failures
set "ignore_memory_list="
set "ignore_memory_list_file=tests_ignore_memory_list.txt"
for /f "usebackq delims=" %%A in ("%ignore_memory_list_file%") do (
    set "ignore_memory_list=!ignore_memory_list! %%A"
)

REM ------------------------------------------------------------------------------------------------------------------ #
REM Determine which tests to run, and run them all, making note of which ones failed and in what fashion               #
REM ------------------------------------------------------------------------------------------------------------------ #

REM Get all of the UTs
set "uts_to_run="
set "uts_to_run_dir=.\bin\ut"
for %%F in ("%uts_to_run_dir%\*") do (
    if /i "%%~xF"==".exe" (
        if defined uts_to_run (
            set "uts_to_run=!uts_to_run!,.\bin\ut\%%~nxF"
        ) else (
            set "uts_to_run=.\bin\ut\%%~nxF"
        )
    )
)

REM Get all of the FTs
set "fts_to_run="
set "fts_to_run_dir=.\bin\ft"
for %%F in ("%fts_to_run_dir%\*") do (
    if /i "%%~xF"==".exe" (
        if defined fts_to_run (
            set "fts_to_run=!fts_to_run!,.\bin\ft\%%~nxF"
        ) else (
            set "fts_to_run=.\bin\ft\%%~nxF"
        )
    )
)

REM Create the cumulative list
set "all_tests_to_run=%uts_to_run% %fts_to_run%"

REM For each test, do the thing
for %%i in (%all_tests_to_run%) do (
    set "test_command=%%i"
    CALL :run_test_update_failed_commands !test_command! !test_command! 0

    REM @todo Re-Invoke run_test_update_failed_commands with an updated valgrind equivalent command
)

REM echo empty line, we need a : or a ( here to prevent the "ECHO is off" message
echo:

REM Report success if failed_commands is empty
if "%failed_commands_count%"=="0" (
    echo %FGGREEN%All tests behaved expectedly!%NORMAL%
    exit /b 0
)

REM Report failures if failed_commands contains failures
echo %FGRED%Failed%NORMAL% commands:
for %%X in (%failed_commands%) do (
    echo   %%X
)
exit /b 1

REM ------------------------------------------------------------------------------------------------------------------ #
REM Helper function to actually run the test and check the error result                                                #
REM ------------------------------------------------------------------------------------------------------------------ #

:run_test_update_failed_commands
REM %~1 gives the test command
REM %~2 gives the command to run (the test command with additional arguments if necessary)
REM %~3 gives whether or not the command is valgrind command
set "arg_test_command=%~1"
set "arg_command_to_run=%~2"
set "arg_is_valgrind=%~3"

REM We make a space padded duplicate of arg_test_name for checking if the arg_test_name is in the space delimited
REM lists for failure and memory expectations
set "arg_test_name="
for %%F in (%arg_test_command%) do (
    set "arg_test_name=%%~nF"
)
set "arg_test_name_padded= %arg_test_name% "

REM @todo Utilize some windows alternative to valgrind
if "%arg_is_valgrind%"=="1" (
    exit /b 0
)

if "%should_pre_print%"=="1" (
    REM @todo use different print statement if we are valgrinding
    echo executing                 : %arg_test_name%
)

REM Run the command with suppressed output and save the exit code
!arg_test_command! >nul 2>&1
set "result=%ERRORLEVEL%"

REM Determine if the test is expected to fail
set "expected_failure=0"
set "expected_failure_list_padded= %expected_failure_list% "
if not "!expected_failure_list_padded:%arg_test_name_padded%=!"=="!expected_failure_list_padded!" (
    set "expected_failure=1"
)

REM Determine if the test is expected to have memory issues
set "ignore_memory=0"
set "ignore_memory_list_padded= %ignore_memory_list% "
if not "!ignore_memory_list_padded:%arg_test_name_padded%=!"=="!ignore_memory_list_padded!" (
    set "ignore_memory=1"
)

REM Update our results
REM @todo Consider the custom exit code for whichever valgrind alternative we end up using.
REM     On linux we use error code 54.
set "did_expected=1"
set "result_message=PLACEHOLDER_RESULT"
if "%expected_failure%"=="1" ( REM We expected to fail
    if "%result%"=="0" (
        REM We succeeded when we should have failed
        set "did_expected=0"
        set /a failed_commands_count+=1
        set "failed_commands=!failed_commands!,%arg_command_to_run%"
        set "result_message=%P_EF%"
    ) else if "%result%"=="139" (
        REM @todo Handle segfaults differently than normal failures
        REM @todo Is this the correct error code for windows segfaults????????
        set "result_message=%F_EF%"
    ) else (
        REM General failure case falls through to this
        set "result_message=%F_EF%"
    )
) else ( REM We expected to succeed
    if "%result%"=="0" (
        REM We succeeded when we should have succeeded
        set "result_message=%P_EP%"
    ) else if "%result%"=="139" (
        REM @todo Handle segfaults differently than normal failures
        REM @todo Is this the correct error code for windows segfaults????????
        set "did_expected=0"
        set /a failed_commands_count+=1
        set "failed_commands=!failed_commands!,%arg_command_to_run%"
        set "result_message=%F_EP%"
    ) else (
        set "did_expected=0"
        set /a failed_commands_count+=1
        set "failed_commands=!failed_commands!,%arg_command_to_run%"
        set "result_message=%F_EP%"
    )
)

REM @todo Update this print to consider the valgrind equivalent
echo %result_message% : %arg_test_name%

REM Return control to the caller
if "%did_expected%"=="1" (
    exit /b 0
) else (
    exit /b 1
)
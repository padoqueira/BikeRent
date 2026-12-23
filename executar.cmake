cmake_minimum_required(VERSION 3.21)
set(raiz "${CMAKE_CURRENT_LIST_DIR}")
set(pasta "${raiz}/build/${CMAKE_HOST_SYSTEM_NAME}")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${raiz}" -B "${pasta}"
    -DCMAKE_BUILD_TYPE=Release COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${pasta}" --config Release
    --target BikeRent COMMAND_ERROR_IS_FATAL ANY)
set(programa "${pasta}/bin/Release/BikeRent")
if(CMAKE_HOST_WIN32)
    string(APPEND programa ".exe")
endif()
execute_process(COMMAND "${programa}" WORKING_DIRECTORY "${raiz}" COMMAND_ERROR_IS_FATAL ANY)

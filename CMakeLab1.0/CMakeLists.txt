# CMakeLists.txt для підпапки CMakeLab1

cmake_minimum_required(VERSION 3.10)
project(CMakeLab1)  # ← БЕЗ КРАПКИ!


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)


add_executable(CMakeLab1  
    CMakeLab1.cpp         
    src/Logger.cpp
    src/ConfigManager.cpp
    src/CommandLineParser.cpp
    src/EventDispatcher.cpp
    src/Order.cpp
    src/OrderValidator.cpp
    src/PriceCalculator.cpp
    src/OrderProcessor.cpp
    src/Report.cpp
    src/ReportFactory.cpp
)

# Налаштування для Visual Studio
set_target_properties(CMakeLab1 PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
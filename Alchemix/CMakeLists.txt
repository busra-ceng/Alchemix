cmake_minimum_required(VERSION 3.16)
project(Alchemix LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt5 5.15 REQUIRED COMPONENTS Core Gui Widgets)

add_library(AlchemixCore STATIC
    src/exceptions/GameException.cpp
    src/exceptions/InsufficientGoldException.cpp
    src/exceptions/InvalidPotionException.cpp
    src/exceptions/OutOfStockException.cpp
    src/models/Customer.cpp
    src/models/CustomerFactory.cpp
    src/game/GameManager.cpp
    src/models/Ingredient.cpp
    src/models/Inventory.cpp
    src/models/Potion.cpp
    src/models/PotionBook.cpp
    src/models/PotionRequest.cpp
    src/models/Shop.cpp
    src/models/Villager.cpp
    src/models/Witch.cpp
    src/exceptions/GameException.h
    src/exceptions/InsufficientGoldException.h
    src/exceptions/InvalidPotionException.h
    src/exceptions/OutOfStockException.h
    src/models/Customer.h
    src/models/CustomerFactory.h
    src/game/GameManager.h
    src/game/CampaignRules.h
    src/models/Ingredient.h
    src/models/Inventory.h
    src/models/Potion.h
    src/models/PotionBook.h
    src/models/PotionRequest.h
    src/models/Shop.h
    src/models/Villager.h
    src/models/Witch.h
)
target_include_directories(AlchemixCore PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/models"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/game"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/exceptions"
)
target_link_libraries(AlchemixCore PUBLIC Qt5::Core)

add_executable(Alchemix
    src/main.cpp
    src/gui/GameOverDialog.cpp
    src/gui/MainWindow.cpp
    src/gui/RecipeBookDialog.cpp
    src/gui/ShopDialog.cpp
    src/gui/GameOverDialog.h
    src/gui/MainWindow.h
    src/gui/RecipeBookDialog.h
    src/gui/ShopDialog.h
    src/gui/UiArt.h
    src/gui/MagicHomePage.h
    src/gui/GameOverDialog.ui
    src/gui/MainWindow.ui
    src/gui/RecipeBookDialog.ui
    src/gui/ShopDialog.ui
    resources/resources.qrc
)
target_include_directories(Alchemix PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/gui")
target_link_libraries(Alchemix PRIVATE AlchemixCore Qt5::Widgets)

include(CTest)
if(BUILD_TESTING)
    foreach(test_name test_inventory_shop test_potion_customer test_game_manager)
        add_executable(${test_name} tests/${test_name}.cpp)
        target_link_libraries(${test_name} PRIVATE AlchemixCore)
        add_test(NAME ${test_name} COMMAND ${test_name})
    endforeach()
    add_executable(test_campaign_rules tests/test_campaign_rules.cpp)
    set_target_properties(test_campaign_rules PROPERTIES AUTOMOC OFF AUTOUIC OFF AUTORCC OFF)
    add_test(NAME test_campaign_rules COMMAND test_campaign_rules)
endif()

set(CMAKE_CXX_STANDARD 17)

# Some test files require JSON.cpp because the JSON symbols are not exported with MSVC.

add_executable(testendpoint TestEndpoint.cpp)
target_link_libraries(testendpoint PRIVATE Cameo::cameo-api-cpp)
target_include_directories(testendpoint PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include/ )
add_test(endpoint testendpoint)

add_executable(testapplicationidentity TestApplicationIdentity.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../src/base/JSON.cpp)
target_link_libraries(testapplicationidentity PRIVATE Cameo::cameo-api-cpp)
target_include_directories(testapplicationidentity PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include/ )
target_include_directories(testapplicationidentity SYSTEM PRIVATE ${RapidJSON_INCLUDE_DIRS}/ )
add_test(applicationidentity testapplicationidentity)

add_executable(testapplicationwithstarteridentity TestApplicationWithStarterIdentity.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../src/base/JSON.cpp)
target_link_libraries(testapplicationwithstarteridentity PRIVATE Cameo::cameo-api-cpp)
target_include_directories(testapplicationwithstarteridentity PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include/ )
target_include_directories(testapplicationwithstarteridentity SYSTEM PRIVATE ${RapidJSON_INCLUDE_DIRS}/ )
add_test(applicationwithstarteridentity testapplicationwithstarteridentity)

add_executable(testidentities TestIdentities.cpp ${CMAKE_CURRENT_SOURCE_DIR}/../src/base/JSON.cpp)
target_link_libraries(testidentities PRIVATE Cameo::cameo-api-cpp)
target_include_directories(testidentities PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include/ )
target_include_directories(testidentities SYSTEM PRIVATE ${RapidJSON_INCLUDE_DIRS}/ )
add_test(identities testidentities)

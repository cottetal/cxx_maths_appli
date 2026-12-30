# Créer une bibliothèque à partir d'un ensemble de fichiers de définitions (.cxx) sans main.
# Ces fichiers ne contiennent pas de fonction main
# Remplacer ... par les fichiers nécessaires 
add_library(particules particules.cxx vecteur.cxx univers.cxx)
target_include_directories(particules PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(simu_vect simulation_vect.cxx)
target_link_libraries(simu_vect particules)

add_executable(simu_univers simulation_univers.cxx)
target_link_libraries(simu_univers particules)
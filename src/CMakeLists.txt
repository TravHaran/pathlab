# Geometry, planning and display data are usable without a graphics context.
add_library(pathlab_geometry
    geometry/Geometry.cpp
    geometry/Clearance.cpp
    geometry/OffsetWaypoints.cpp
    geometry/Triangulation.cpp
)
target_include_directories(pathlab_geometry PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_library(pathlab_graph
    graph/VisibilityGraph.cpp
    graph/ClearanceVisibilityGraph.cpp
)
target_link_libraries(pathlab_graph PUBLIC pathlab_geometry)

add_library(pathlab_planners
    planners/AStar.cpp
    planners/BFS.cpp
    planners/Dijkstra.cpp
    planners/RRT.cpp
)
target_link_libraries(pathlab_planners PUBLIC pathlab_geometry)

add_library(pathlab_rrt_display app/RRTDisplay.cpp)
target_link_libraries(pathlab_rrt_display PUBLIC pathlab_planners)

if(NOT PATHLAB_BUILD_GUI)
    return()
endif()

add_library(pathlab_visualization visualization/Renderer.cpp)
target_include_directories(pathlab_visualization PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(pathlab_visualization PUBLIC SFML::Graphics)

add_library(pathlab_ui
    ui/PathlabUI.cpp
    ui/PathlabUIInteraction.cpp
    ui/PathlabUILayout.cpp
    ui/PathlabSidebar.cpp
)
target_include_directories(pathlab_ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(pathlab_ui PUBLIC SFML::Graphics)

add_library(pathlab_app app/PathlabApp.cpp app/PathlabAppRendering.cpp)
target_link_libraries(pathlab_app
    PUBLIC pathlab_ui pathlab_graph
    PRIVATE pathlab_planners pathlab_rrt_display pathlab_visualization
)

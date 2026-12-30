# Historical milestones remain individually buildable outside the application.
add_library(pathlab_demo_panel ../src/visualization/DemoPanel.cpp)
target_link_libraries(pathlab_demo_panel PUBLIC pathlab_visualization)

add_custom_target(pathlab_demos)
function(pathlab_demo name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE pathlab_visualization ${ARGN})
    set_target_properties(${name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
    add_dependencies(pathlab_demos ${name})
endfunction()

pathlab_demo(demo_1a demo_1a_segment_intersection.cpp pathlab_geometry)
pathlab_demo(demo_1b demo_1b_point_in_polygon.cpp pathlab_geometry)
pathlab_demo(demo_1c demo_1c_path_collision.cpp pathlab_geometry)
pathlab_demo(demo_2a demo_2a_visibility_graph.cpp pathlab_graph)
pathlab_demo(demo_2b demo_2b_dijkstra.cpp pathlab_graph pathlab_planners)
pathlab_demo(demo_2c demo_2c_interactive_planner.cpp pathlab_graph pathlab_planners pathlab_demo_panel)
pathlab_demo(demo_2d demo_2d_interactive_planner.cpp pathlab_graph pathlab_planners pathlab_demo_panel)

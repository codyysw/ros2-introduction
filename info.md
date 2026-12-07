### A) HOW TO SKAKAJKA:

1. colcon build --cmake-args -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

2. install C/C++

3. Ctrl+Shift+P -> C/C++: Edit Configurations (JSON)

4. in .vscode/c_cpp_properties.json add a line:
`"compileCommands": "${workspaceFolder}/build/compile_commands.json"`
in the "configuartions" block

### B) ROS2 ADJUSTABLE PARAMETERS GOOD PRACTICE:

Instead of going for constexpr in the code, in node constructor you can do:
`this->declare_parameter<int>("window_size", 10)`
Then you can create `config/params.yaml` file that should look eg like this:
```
data_collector:
  ros__parameters:
    publish_period_ms: 100

data_filter:
  ros__parameters:
    window_size: 20
```
And it should set all the parameters stated in the code.

Note: Topics are not included in this philosophy. We can put them in include/x.hpp file maybe ??

### TODO:
[DONE] data_filter should send a topic based on the external condition, not the timer - how to

intra-proccess communication between heavily depended Nodes - when to use it?

[DONE] launch file - when to make it and how does it work?

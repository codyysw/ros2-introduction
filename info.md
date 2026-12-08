### A) HOW TO SKAKAJKA:

1. colcon build --cmake-args -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

2. install C/C++

3. Ctrl+Shift+P -> C/C++: Edit Configurations (JSON)

4. in .vscode/c_cpp_properties.json add a line:
`"compileCommands": "${workspaceFolder}/build/compile_commands.json"`
in the "configuartions" block

---

**[TODO] [A FUTURE QUESTION]:** intra-proccess communication between heavily depended Nodes - when to use it?


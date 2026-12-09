# ros2-introduction
This repo is a sandbox for learning Docker and ROS 2 basics.

## DOCKER CHEATSHEET

### Build the container
```bash
docker compose up -d                    # start the container (builds the image only if it doesn't exist)
docker compose up -d --build            # rebuild the image and recreate the container if it changed
docker compose up -d --force-recreate   # recreate the container without rebuilding - e.g. after editing a config file
```

### Enter the container from CLI
```bash
docker compose exec ros2 bash                                  # as default user
docker compose exec -u root ros2 /ros_entrypoint.sh bash       # as root
```

### Docker diagostics

```bash
docker ps                          # global containers state
docker stats --no-stream           # cpu & ram docker global usage 
docker images                      # prints currently downloaded and built images
docker system df                   # disk space taken by docker

docker compose ps                  # project container state
docker compose logs -f             # see container logs live
```

### Copy files local <-> docker

```bash
docker compose cp ros2:/path/in/container ./on/pc # docker -> local
docker compose cp ./on/pc ros2:/path/in/container # local -> docker
```

### BTW
> For any administrative changes almost always should change `Dockerfile` or `docker-compose.yaml` since every change made inside docker will be lost on the next container reload



-----

## My ROS2 CONVENTIONS:

### Naming cases and prefixes:

1. class names - `PascalCase`
2. class (nodes) names outside of C++ - `snake_case`
3. functions/methods names - `camelCase`
4. member/static variables - `m_snake_case / s_snake_case`
5. other variables - `snake_case`
6. variables outside of C++ (ros parameters) - `snake_case`, the prefix is cut here

### Topic organization

1. Always in `snake_case`
2. organize in groups with `/subgroup/topic` - TBI
3. for now we will stick with describing all topics in readme and leaving the raw c-string in the code itself
4. remappings might come in handy later on
5. namespaces might also be useful to avoid some mess. to be investigated

### Cheatsheet for the commands & my own aliases

```bash
cb                                                            # goes to root workspace dir and builds entire workspace.
sws                                                           # sources `./install/setup.bash` file
ros2 run <pkg_name> <node_name> --ros-args --log-level debug  # runs a ros node. optional flag for debug prints
ros2 launch <pkg_name> <launch_file>                          # launches the package based on launch file
colcon clear workspace                                        # removes all build-related directories
```

### Other useful ros2 commands

```bash
colcon build --packages-select PACKAGE     # build only one package
ros2 run demo_nodes_cpp talker            # test: talker
ros2 run demo_nodes_cpp listener          # test: listener
ros2 node list                            # print working nodes
ros2 topic list                           # print working topics
ros2 topic echo /chatter                  # peek on current chatter
```

## VSCODE Settings

I've set up the "skakajka" for ros2 library but since these are local setups the configuration file is not in the repo. See [info.md](./info.md) file for further instructions on this one.

I've also downloaded `Python` extension for the syntax highlighting and PyLance warnings


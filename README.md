# ros2-introduction
This repo is a sandbox for learning Docker and ROS 2 basics. Below there's a docker cheatsheet created by me


### Enter the container from CLI
```bash
docker compose exec ros2 bash                                  # as default user
docker compose exec -u root ros2 /ros_entrypoint.sh bash       # as root
```

### Inside the container - ros2 commands

```bash
cb                                        # colcon build --symlink-install w /ros2_ws
sws                                       # source /ros2_ws/install/setup.bash
colcon build --packages-select PACKAGE     # build only one package
ros2 run demo_nodes_cpp talker            # test: talker
ros2 run demo_nodes_cpp listener          # test: listener
ros2 node list                            # print working nodes
ros2 topic list                           # print working topics
ros2 topic echo /chatter                  # peek on current chatter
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

FROM osrf/ros:jazzy-desktop

RUN apt-get update && apt-get install -y \
        vim \
		plocate \
        mesa-utils \
  && apt-get clean \
  && rm -rf /var/lib/apt/lists/* \
  && updatedb

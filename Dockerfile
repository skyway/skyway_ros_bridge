FROM ubuntu:24.04

ARG UID=1000
ARG GID=1000

ENV DEBIAN_FRONTEND=noninteractive
ENV TZ=Asia/Tokyo
ENV ROS_DISTRO=jazzy

RUN apt update && apt install -y --no-install-recommends \
    tzdata \
    locales \
    curl \
    unzip \
    gnupg2 \
    ca-certificates \
    lsb-release \
    software-properties-common \
    sudo \
    less \
    vim \
    git \
    build-essential \
    curl \
    gnupg2 \
    clang \
    clangd \
    && add-apt-repository universe \
    && rm -rf /var/lib/apt/lists/* \
    && apt clean

RUN curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key \
    | gpg --dearmor -o /usr/share/keyrings/ros-archive-keyring.gpg \
    && sh -c 'echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu $(lsb_release -cs) main" > /etc/apt/sources.list.d/ros2.list' \
    && apt update \
    && apt install -y ros-${ROS_DISTRO}-desktop ros-dev-tools \
    && rm -rf /var/lib/apt/lists/* \
    && apt clean

RUN rosdep init && rosdep update

RUN echo "source /opt/ros/${ROS_DISTRO}/setup.bash" >> /etc/bash.bashrc

RUN apt update && apt install -y \
    clang \
    cmake \
    libstdc++-12-dev \
    libavcodec-dev \
    libglib2.0-dev \
    libx11-dev \
    make \
    pulseaudio \
    v4l2loopback-dkms \
    v4l-utils \
    && rm -rf /var/lib/apt/lists/* \
    && apt clean

RUN set -eux; \
    if ! getent group "${GID}" >/dev/null; then groupadd -g "${GID}" app; fi; \
    if ! getent passwd "${UID}" >/dev/null; then useradd -u "${UID}" -g "${GID}" -s /bin/bash app; fi

USER ${UID}:${GID}
WORKDIR /workspace

CMD ["bash"]
#!/bin/sh


apt update && apt install -y \
    cmake g++ \
    qt6-base-dev qt6-multimedia-dev qt6-websockets-dev ffmpeg

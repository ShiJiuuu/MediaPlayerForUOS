#!/bin/sh

cmake -S . -B build && cd build && make && sudo cp DeepinMediaPlayer_V_test /usr/local/bin/emoplayer && cd .. && sudo cp ./icon.jpeg /usr/local/share/emoplayer.jpeg && cp ./emoplayer.desktop ~/Desktop

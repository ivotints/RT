#! /bin/bash

wget https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2204/x86_64/cuda-ubuntu2204.pin
sudo mv cuda-ubuntu2204.pin /etc/apt/preferences.d/cuda-repository-pin-600
wget https://developer.download.nvidia.com/compute/cuda/12.2.2/local_installers/cuda-repo-ubuntu2204-12-2-local_12.2.2-535.104.05-1_amd64.deb
sudo dpkg -i cuda-repo-ubuntu2204-12-2-local_12.2.2-535.104.05-1_amd64.deb
sudo cp /var/cuda-repo-ubuntu2204-12-2-local/cuda-*-keyring.gpg /usr/share/keyrings/
sudo apt-get update
wget http://archive.ubuntu.com/ubuntu/pool/main/n/ncurses/libtinfo5_6.3-2ubuntu0.1_amd64.deb
sudo dpkg -i libtinfo5_6.3-2ubuntu0.1_amd64.deb
sudo apt install cuda-toolkit-12-2

# 1. Добавляем версии в систему alternatives
sudo update-alternatives --install /usr/local/cuda cuda /usr/local/cuda-12.2 122
sudo update-alternatives --install /usr/local/cuda cuda /usr/local/cuda-12.5 125

# 2. Выбираем версию по умолчанию (12.2)
sudo update-alternatives --config cuda
sudo update-alternatives --config cuda-12
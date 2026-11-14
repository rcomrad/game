#!/bin/bash
set -exu

sudo apt install -y git curl zsh
sh -c "$(curl -fsSL https://raw.githubusercontent.com/ohmyzsh/ohmyzsh/master/tools/install.sh)"

rm ~/.zshrc
cp .zshrc ~/.zshrc

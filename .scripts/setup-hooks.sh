#!/bin/sh
set -eu

git config core.hooksPath .githooks
printf '%s\n' 'Hook de commits activado.'

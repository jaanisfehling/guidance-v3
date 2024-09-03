#!/bin/sh
trap 'kill $(jobs -p)' EXIT; until ./NavigationServerExec & wait; do
    echo "Server crashed with exit code $?. Respawning..." >&2
    sleep 5
done
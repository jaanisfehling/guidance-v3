#!/bin/sh

docker buildx create --use
docker buildx build --platform linux/arm/v7 -t guidance-v3:dev --load .
docker buildx rm

docker save -o ./guidance-v3.tar guidance-v3:dev
scp ./guidance-v3.tar admin@navigation-rpi.local:/home/admin/navigation

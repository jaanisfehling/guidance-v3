FROM node:22 AS vite-builder

WORKDIR /app

COPY ./ui4 .

RUN npm ci
RUN npm run build


FROM alpine:3.20 AS cpp-builder

WORKDIR /app

COPY ./server .

RUN apk update && apk add g++ cmake make git boost-dev sqlite-dev boost-log boost-log_setup boost-system boost-filesystem paho-mqtt-c-dev
RUN rm -rf build && mkdir build && cd build && cmake -DCMAKE_BUILD_TYPE=Release .. && make


FROM alpine:3.20

WORKDIR /app

RUN apk update && apk add --no-cache libstdc++ sqlite-libs boost-log boost-log_setup boost-system boost-filesystem paho-mqtt-c

COPY --from=vite-builder /app/dist www/
COPY --from=cpp-builder /app/build/navigation-exec .
COPY --from=cpp-builder /app/build/_deps/pahomqttcpp-build/src/libpaho-mqttpp3.so.1 /usr/lib/
COPY server/run-release.sh server/run-test.sh ./

RUN mkdir -p /var/log/navigation && chmod 777 /var/log/navigation
ENV DOC_ROOT=/app/www
ENV DB_PATH="navigation.sqlite3"
EXPOSE 9000

ENTRYPOINT ["./run-release.sh"]

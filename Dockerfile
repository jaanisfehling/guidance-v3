FROM node:22 AS vite-builder

WORKDIR /app

COPY ./ui4 .

RUN npm ci
RUN npm run build

FROM gcc:14 AS cpp-builder

WORKDIR /app

COPY ./server .

RUN apt-get update && apt-get install -y cmake libboost-all-dev
RUN mkdir build && cd build && cmake .. && make

FROM debian:bookworm-slim

WORKDIR /app

RUN apt-get-update

COPY --from=cpp-builder /app/build/NavigationServerExec ./NavigationServerExec
COPY --from=vite-builder /app/dist www/
COPY ./server/run-release.sh .

ENV DOC_ROOT=/app/www

EXPOSE 9000

CMD ["./run-release.sh"]

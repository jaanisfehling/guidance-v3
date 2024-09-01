FROM node:22 AS vite-builder

WORKDIR /app

COPY ./ui4 .

RUN npm ci
RUN npm run build

FROM gcc:14 AS cpp-builder

WORKDIR /app

COPY ./server .

RUN apt update && apt install -y cmake
RUN wget -O boost_1_84_0.tar.gz https://sourceforge.net/projects/boost/files/boost/1.84.0/boost_1_84_0.tar.gz/download; \
    tar xzvf boost_1_84_0.tar.gz

ENV BOOST_ROOT=/app/boost_1_84_0

RUN mkdir build && cd build && cmake .. && make

FROM debian:bookworm-slim

WORKDIR /app

RUN apt update

COPY --from=cpp-builder /app/build/NavigationServerExec ./NavigationServerExec
COPY --from=vite-builder /app/dist www/
COPY ./server/run-release.sh .

ENV DOC_ROOT=/app/www

EXPOSE 9000

CMD ["./run-release.sh"]

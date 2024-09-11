FROM node:22 AS vite-builder

WORKDIR /app

COPY ./ui4 .

RUN npm ci
RUN npm run build


FROM alpine:3.20 AS cpp-builder

WORKDIR /app

COPY ./server .

RUN apk update && apk add g++ cmake make git boost-dev sqlite-dev
RUN mkdir build && cd build && cmake -DBUILD_SHARED_LIBS=OFF .. && make


FROM alpine:3.20

WORKDIR /app

RUN apk update && apk add libstdc++ sqlite-libs

COPY --from=cpp-builder /app/build/NavigationServerExec .
COPY --from=vite-builder /app/dist www/
COPY server/run-release.sh .
COPY mock_data/ mock_data/

ENV DOC_ROOT=/app/www

EXPOSE 9000

ENTRYPOINT ["./run-release.sh"]

FROM ghcr.io/userver-framework/ubuntu-22.04-userver:latest AS build

WORKDIR /app
COPY . .

RUN cmake -S . -B build -GNinja -DSCHEMEUSERVER_FETCH_USERVER=OFF \
    && cmake --build build --target scheme-userver -j

FROM ghcr.io/userver-framework/ubuntu-22.04-userver:latest AS runtime

WORKDIR /app
COPY --from=build /app/build/scheme-userver /app/scheme-userver
COPY --from=build /app/backend/configs /app/backend/configs

EXPOSE 8080

CMD ["/app/scheme-userver", "--config", "/app/backend/configs/static_config.yaml", "--config_vars", "/app/backend/configs/config_vars.yaml"]

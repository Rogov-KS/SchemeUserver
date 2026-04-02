# SchemeUserver

Mini full-stack project:
- C++ backend on `userver`
- minimal one-page frontend on `React`
- Scheme expression runtime embedded into backend

## Project structure

- `backend/` — backend sources (`/hello`, `/run`) and embedded Scheme runtime
- `backend/configs/` — `userver` static config and variables
- `frontend/` — Vite + React app
- `docker-compose.yml` — run backend + frontend together

## API

- `GET /hello`
  - response example:
  - `{"message":"Hello from SchemeUserver backend!"}`

- `POST /run`
  - request body:
  - `{"expression":"(+ 1 (* 2 3))"}`
  - response example:
  - `{"ok":true,"expression":"(+ 1 (* 2 3))","result":"7"}`

Supported operators in embedded Scheme runtime:
- `+`
- `-`
- `*`
- `/`

## Run with Docker Compose

```bash
docker compose up --build
```

After start:
- frontend: `http://localhost:5173`
- backend: `http://localhost:8080`

## Local run (without Docker)

### Backend

If `userver` is already installed on the system:

```bash
cmake -S . -B build -GNinja -DSCHEMEUSERVER_FETCH_USERVER=OFF
cmake --build build --target scheme-userver -j
./build/scheme-userver --config backend/configs/static_config.yaml --config_vars backend/configs/config_vars.yaml
```

If you want CMake to fetch `userver` automatically:

```bash
cmake -S . -B build -GNinja -DSCHEMEUSERVER_FETCH_USERVER=ON
cmake --build build --target scheme-userver -j
./build/scheme-userver --config backend/configs/static_config.yaml --config_vars backend/configs/config_vars.yaml
```

### Frontend

```bash
cd frontend
npm install
npm run dev -- --host 0.0.0.0 --port 5173
```
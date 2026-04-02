[README in Russian](README.ru.md)

# SchemeUserver

Mini full-stack project: a C++ **userver** backend with an embedded Scheme expression runtime and a minimal one-page **React** frontend that sends expressions to the server over HTTP.

## Run with Docker

```bash
docker compose up --build
```

Then open **http://localhost:5173** in your browser for the frontend (Vite). The backend API is at **http://localhost:8080** if you need it directly.

## Project structure

- `backend/` — backend sources (`/health`, `/run`) and embedded Scheme runtime
- `backend/configs/` — `userver` static config and variables
- `frontend/` — Vite + React app
- `docker-compose.yml` — run backend + frontend together

## API

- `GET /health`
  - response example:
  - `{"ok":true}`

- `POST /run`
  - request body:
  - `{"expression":"(+ 1 (* 2 3))"}`
  - response example:
  - `{"ok":true,"expression":"(+ 1 (* 2 3))","result":"7"}`

The `expression` field may contain several top-level forms; they run in order, and the **last** value is returned.

Embedded Scheme subset (not full R5RS):

- Built-in arithmetic: `+`, `-`, `*`, `/`
- Comparisons (return `1` or `0`): `>`, `<`, `<=`, `>=`, `=`
- Special forms: `define`, `if`, `begin`, `lambda`
- User-defined procedures (including recursion), e.g. `(begin (define (fact n) (if (<= n 1) 1 (* n (fact (- n 1))))) (fact 5))` → `120`

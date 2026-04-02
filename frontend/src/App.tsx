import { useState } from "react";

type RunResponse = {
  ok: boolean;
  expression?: string;
  result?: string;
  error?: string;
};

function App() {
  const [helloResult, setHelloResult] = useState<string>("");
  const [helloError, setHelloError] = useState<string>("");
  const [expression, setExpression] = useState<string>("(+ 1 (* 2 3))");
  const [runResult, setRunResult] = useState<RunResponse | null>(null);
  const [isLoadingHello, setIsLoadingHello] = useState(false);
  const [isRunningScheme, setIsRunningScheme] = useState(false);

  const callHello = async () => {
    setIsLoadingHello(true);
    setHelloError("");
    setHelloResult("");
    try {
      const response = await fetch("/api/hello");
      if (!response.ok) throw new Error(`HTTP ${response.status}`);
      const payload = (await response.json()) as { message?: string };
      setHelloResult(payload.message ?? "Empty message");
    } catch (error) {
      setHelloError(error instanceof Error ? error.message : "Request failed");
    } finally {
      setIsLoadingHello(false);
    }
  };

  const runScheme = async () => {
    setIsRunningScheme(true);
    setRunResult(null);
    try {
      const response = await fetch("/api/run", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ expression }),
      });
      const payload = (await response.json()) as RunResponse;
      setRunResult(payload);
    } catch (error) {
      setRunResult({
        ok: false,
        error: error instanceof Error ? error.message : "Request failed",
      });
    } finally {
      setIsRunningScheme(false);
    }
  };

  return (
    <main className="page">
      <h1>SchemeUserver</h1>

      <section className="card">
        <h2>Step 1/2: hello from backend</h2>
        <button onClick={callHello} disabled={isLoadingHello}>
          {isLoadingHello ? "Loading..." : "Call /hello"}
        </button>
        {helloResult && <p className="ok">{helloResult}</p>}
        {helloError && <p className="error">{helloError}</p>}
      </section>

      <section className="card">
        <h2>Step 3: run Scheme expression</h2>
        <textarea
          rows={5}
          value={expression}
          onChange={(event) => setExpression(event.target.value)}
        />
        <button onClick={runScheme} disabled={isRunningScheme}>
          {isRunningScheme ? "Running..." : "Run /run"}
        </button>
        {runResult && (
          <pre className={runResult.ok ? "ok" : "error"}>
            {JSON.stringify(runResult, null, 2)}
          </pre>
        )}
      </section>
    </main>
  );
}

export default App;

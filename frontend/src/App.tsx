import { useState } from "react";

type RunResponse = {
  ok: boolean;
  expression?: string;
  result?: string;
  error?: string;
};

function App() {
  const [expression, setExpression] = useState<string>("(+ 1 (* 2 3))");
  const [runResult, setRunResult] = useState<RunResponse | null>(null);
  const [isRunningScheme, setIsRunningScheme] = useState(false);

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
        <h2>Welcome</h2>
        <p>
          Try a Scheme expression below and run it on the backend interpreter.
        </p>
      </section>

      <section className="card">
        <h2>Scheme expression</h2>
        <textarea
          rows={5}
          value={expression}
          onChange={(event) => setExpression(event.target.value)}
        />
        <button onClick={runScheme} disabled={isRunningScheme}>
          Run
        </button>
        {runResult && (
          <pre className={runResult.ok ? "ok" : "error"}>
            {JSON.stringify(runResult, null, 2)}
          </pre>
        )}
      </section>

      <section className="card">
        <details>
          <summary>Scheme syntax quick reference</summary>
          <p>
            Everything is an S-expression: <code>(operator arg1 arg2)</code>. You can
            put several top-level forms in one request; they run in order and the last
            value is returned.
          </p>
          <ul>
            <li>Numbers: <code>42</code>, <code>-7</code></li>
            <li>Arithmetic: <code>(+ 1 2)</code>, <code>(* 2 3)</code></li>
            <li>Nested calls: <code>(+ 1 (* 2 3))</code></li>
            <li>Definitions: <code>(define x 10)</code></li>
            <li>Functions: <code>(define (square x) (* x x))</code></li>
            <li>
              Conditionals (with <code>x</code> in scope):{" "}
              <code>
                (begin (define x 10) (if (&gt; x 0) x 0))
              </code>
            </li>
            <li>
              Two functions then a call:{" "}
              <code>
                (begin (define (square x) (* x x)) (define (sum-of-squares a b) (+
                (square a) (square b))) (sum-of-squares 3 4))
              </code>
            </li>
            <li>
              Recursive factorial:{" "}
              <code>
                (begin (define (fact n) (if (&lt;= n 1) 1 (* n (fact (- n 1)))))
                (fact 5))
              </code>
            </li>
          </ul>
        </details>
      </section>

    </main>
  );
}

export default App;

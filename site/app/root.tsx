import "./app.css";

import type { ReactNode } from "react";
import {
  Links,
  Meta,
  NavLink,
  Outlet,
  Scripts,
  ScrollRestoration,
  useLoaderData,
} from "react-router";

import { readSite } from "./data/generated.server.ts";

export function loader() {
  const { repo, commit } = readSite();
  return { repo, commit };
}

/** The data is fixed when the site is built. */
export const shouldRevalidate = () => false;

const NAV = [
  { to: "/", label: "Progress", end: true },
  { to: "/functions", label: "Functions", end: false },
  { to: "/views", label: "Code views", end: false },
];

const NAV_LINK = "rounded-sm py-1 outline-accent focus-visible:outline-2 hover:text-ink";

export function Layout({ children }: { children: ReactNode }) {
  return (
    <html lang="en" className="scroll-smooth bg-page">
      <head>
        <meta charSet="utf-8" />
        <meta name="viewport" content="width=device-width, initial-scale=1" />
        <Meta />
        <Links />
      </head>
      <body className="flex min-h-dvh flex-col text-ink antialiased">
        {children}
        <ScrollRestoration />
        <Scripts />
      </body>
    </html>
  );
}

export default function App() {
  const { repo, commit } = useLoaderData<typeof loader>();
  const github = `https://github.com/${repo}`;
  return (
    <>
      <header className="border-b border-line">
        <nav className="mx-auto flex w-full max-w-6xl flex-wrap items-center gap-x-4 gap-y-1 px-4 py-3 text-muted max-sm:text-sm sm:gap-x-5 sm:px-6">
          <NavLink to="/" className={`${NAV_LINK} font-semibold text-ink sm:mr-auto max-sm:w-full`}>
            mm3d-decomp
          </NavLink>
          {NAV.map(({ to, label, end }) => (
            <NavLink
              key={to}
              to={to}
              end={end}
              className={({ isActive }) => `${NAV_LINK} ${isActive ? "font-medium text-ink" : ""}`}
            >
              {label}
            </NavLink>
          ))}
          <a className={NAV_LINK} href={github}>
            GitHub
          </a>
        </nav>
      </header>
      <main className="mx-auto w-full max-w-6xl flex-1 px-4 pb-8 sm:px-6">
        <Outlet />
      </main>
      <footer className="mx-auto w-full max-w-6xl px-4 pb-10 text-sm text-muted sm:px-6">
        <p>
          The project&apos;s own code and documentation are in the public domain (
          <a className="underline" href={`${github}/blob/main/LICENSE`}>
            CC0 1.0
          </a>
          ). <em>The Legend of Zelda: Majora&apos;s Mask 3D</em>, its code and its assets are
          copyright Nintendo and Grezzo; none of them are on this site or in the repository. This is
          an unofficial project, not affiliated with or endorsed by Nintendo or Grezzo.
        </p>
        {commit && (
          <p className="mt-2">
            Built from commit{" "}
            <a className="underline" href={`${github}/commit/${commit}`}>
              {commit.slice(0, 7)}
            </a>
            .
          </p>
        )}
      </footer>
    </>
  );
}

export function ErrorBoundary() {
  return (
    <main className="mx-auto w-full max-w-6xl px-4 py-16 sm:px-6">
      <h1 className="text-2xl font-semibold">There is no such page</h1>
      <p className="mt-2 text-muted">
        <a className="text-link underline" href={import.meta.env.BASE_URL}>
          Go to the project&apos;s progress
        </a>
      </p>
    </main>
  );
}

/**
 * Puts the built site together as GitHub Pages serves it, in build/pages/mm3d-decomp/.
 *
 * React Router writes the pages below the base path and their assets beside it; here they share one
 * folder. The page it makes for unknown addresses becomes 404.html, and .nojekyll has Pages serve
 * every file as it is.
 */
import { cp, rename, rm, writeFile } from "node:fs/promises";
import { fileURLToPath } from "node:url";

import config from "../react-router.config.ts";

const build = new URL("../build/", import.meta.url);
const client = new URL("client/", build);
const pages = new URL(`pages${config.basename}`, build);

await rm(new URL("pages/", build), { recursive: true, force: true });
await cp(client, pages, { recursive: true });
await rename(new URL("index.html", pages), new URL("404.html", pages));
const nested = new URL(`.${config.basename}`, pages);
await cp(nested, pages, { recursive: true });
await rm(nested, { recursive: true });
await writeFile(new URL(".nojekyll", pages), "");
console.log(`assembled ${fileURLToPath(pages)}`);

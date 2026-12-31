import { defineConfig } from "@playwright/test";

/** Tests of the built site in a browser: run `npm run build` first. */
export default defineConfig({
  testDir: "e2e",
  fullyParallel: true,
  forbidOnly: Boolean(process.env["CI"]),
  reporter: "list",
  use: { baseURL: "http://127.0.0.1:4174/mm3d-decomp/" },
  projects: [
    { name: "phone", use: { viewport: { width: 360, height: 740 }, hasTouch: true } },
    { name: "tablet", use: { viewport: { width: 768, height: 1024 }, colorScheme: "dark" } },
    { name: "desktop", use: { viewport: { width: 1440, height: 900 } } },
  ],
  webServer: {
    command: "sirv build/pages --port 4174 --host 127.0.0.1 --quiet",
    url: "http://127.0.0.1:4174/mm3d-decomp/",
  },
});

import { expect, test } from "@playwright/test";

const PAGES = {
  "": "Rebuilding Majora's Mask 3D's code in C",
  functions: "Functions",
  views: "Code views",
  "views/explorer": "Call graph explorer",
  "views/pyramid": "The pyramid",
  "views/deps": "File dependency map",
  "views/scatter": "Size and callers",
  "views/treemap": "Where the remaining work is",
  "views/progress": "Progress over time",
  "views/pools": "Remaining work by kind",
};

/** The longest a page may hold up the browser at once, in milliseconds. */
const LONGEST_TASK = 200;

for (const [path, heading] of Object.entries(PAGES)) {
  test(`/${path} loads whole and fits the screen`, async ({ page }) => {
    const problems: string[] = [];
    page.on("console", (message) => {
      if (["error", "warning"].includes(message.type())) problems.push(message.text());
    });
    page.on("pageerror", (error) => problems.push(error.message));
    await page.addInitScript(() => {
      const tasks: number[] = [];
      Object.assign(window, { tasks });
      new PerformanceObserver((list) => {
        tasks.push(...list.getEntries().map((entry) => entry.duration));
      }).observe({ type: "longtask", buffered: true });
    });

    await page.goto(path);
    await expect(page.getByRole("heading", { level: 1 })).toHaveText(heading);
    await page.getByRole("contentinfo").scrollIntoViewIfNeeded();
    await expect(page.getByRole("status")).toHaveCount(0);

    const sideways = await page.evaluate(
      () => document.documentElement.scrollWidth - window.innerWidth,
    );
    expect(sideways).toBeLessThanOrEqual(0);
    const tasks = await page.evaluate(() => (window as unknown as { tasks: number[] }).tasks);
    expect(Math.max(0, ...tasks)).toBeLessThan(LONGEST_TASK);
    expect(problems).toEqual([]);
  });
}

test("a page that does not exist says so", async ({ page }) => {
  await page.goto("404.html");
  await expect(page.getByRole("heading", { level: 1 })).toHaveText("There is no such page");
});

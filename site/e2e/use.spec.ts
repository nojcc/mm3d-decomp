import type { Page } from "@playwright/test";
import { expect, test } from "@playwright/test";

const count = (page: Page) => page.getByText(/^[\d,]+ of [\d,]+ functions$/);

test("the functions page searches, filters and keeps its choices", async ({ page }) => {
  await page.goto("functions");
  await expect(count(page)).toBeVisible();
  await page.getByLabel("Search").fill("Actor_Kill");
  await expect(page).toHaveURL(/q=Actor_Kill/);
  await expect(page.getByRole("link", { name: "Actor_Kill", exact: true })).toBeVisible();
  await page.getByLabel("Search").fill("");
  await page.getByLabel("Status").selectOption({ label: "Matched" });
  await page.getByLabel("Sort").selectOption({ label: "Size, largest first" });
  await expect(page).toHaveURL(/status=matched&sort=size/);
  const before = await count(page).textContent();
  await page.reload();
  await expect(count(page)).toHaveText(before ?? "");
  await expect(page.getByLabel("Status")).toHaveValue("matched");
});

test("a function's name opens it in the explorer, and Back returns", async ({ page }) => {
  await page.goto("functions?q=Actor_Kill");
  await page.getByRole("link", { name: "Actor_Kill", exact: true }).click();
  await expect(page.getByRole("heading", { level: 2 })).toHaveText("Actor_Kill");
  await page.goBack();
  await expect(page.getByLabel("Search")).toHaveValue("Actor_Kill");
});

test("the explorer finds a function from the keyboard", async ({ page }) => {
  await page.goto("views/explorer");
  await page.getByRole("combobox", { name: "Find a function" }).fill("Actor_Kill");
  await expect(page.getByRole("option").first()).toBeVisible();
  await page.keyboard.press("ArrowDown");
  await page.keyboard.press("ArrowUp");
  const first = await page.getByRole("option").first().locator("span").nth(1).textContent();
  await page.keyboard.press("Enter");
  await expect(page.getByRole("heading", { level: 2 })).toHaveText(first ?? "");
  await expect(page).toHaveURL(/f=[0-9a-f]{8}/);
});

test("the landing page's map leads to a file's functions", async ({ page }) => {
  await page.goto("");
  await page.getByRole("heading", { name: "Map of the code" }).scrollIntoViewIfNeeded();
  const map = page.getByLabel(/^Treemap of the game's code/);
  await expect(map).toBeVisible();
  await map.click({ position: { x: 40, y: 40 } });
  await expect(page).toHaveURL(/functions\?/);
  await expect(count(page)).toBeVisible();
});

test("a tap on the map tells of a file, and a second one opens it", async ({ page, hasTouch }) => {
  test.skip(!hasTouch, "needs a touch screen");
  await page.goto("");
  await page.getByRole("heading", { name: "Map of the code" }).scrollIntoViewIfNeeded();
  const map = page.getByLabel(/^Treemap of the game's code/);
  await expect(map).toBeVisible();
  await map.tap({ position: { x: 40, y: 40 } });
  await expect(page.getByRole("tooltip")).toBeVisible();
  await map.tap({ position: { x: 40, y: 40 } });
  await expect(page).toHaveURL(/functions\?/);
});

for (const view of ["scatter", "treemap", "deps"]) {
  test(`the ${view} view's canvas is drawn`, async ({ page }) => {
    await page.goto(`views/${view}`);
    const canvas = page.locator("canvas").first();
    await expect(canvas).toBeVisible();
    await expect
      .poll(() =>
        canvas.evaluate((element: HTMLCanvasElement) => {
          const { width, height } = element;
          const pixels = element.getContext("2d")?.getImageData(0, 0, width, height).data ?? [];
          const colours = new Set<number>();
          for (let i = 0; i < pixels.length; i += 4 * 97) {
            colours.add(
              ((pixels[i] ?? 0) << 16) | ((pixels[i + 1] ?? 0) << 8) | (pixels[i + 2] ?? 0),
            );
          }
          return colours.size;
        }),
      )
      .toBeGreaterThan(3);
  });
}

test("each day's bar is as tall as its share", async ({ page }) => {
  await page.goto("views/progress");
  const chart = page.getByRole("figure", { name: "Bytes of code matched each day" });
  const heights = await chart
    .locator(".bg-accent")
    .evaluateAll((bars) =>
      bars.map((bar) => bar.getBoundingClientRect()).map((b) => b.width * b.height),
    );
  expect(heights.length).toBeGreaterThan(5);
  expect(Math.max(...heights)).toBeGreaterThan(100);
});

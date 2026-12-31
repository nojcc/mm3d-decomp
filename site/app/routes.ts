import type { RouteConfig } from "@react-router/dev/routes";
import { index, prefix, route } from "@react-router/dev/routes";

export default [
  index("routes/home.tsx"),
  route("functions", "routes/functions.tsx"),
  ...prefix("views", [
    index("routes/views/index.tsx"),
    route("explorer", "routes/views/explorer.tsx"),
    route("pyramid", "routes/views/pyramid.tsx"),
    route("deps", "routes/views/deps.tsx"),
    route("scatter", "routes/views/scatter.tsx"),
    route("treemap", "routes/views/treemap.tsx"),
    route("progress", "routes/views/progress.tsx"),
    route("pools", "routes/views/pools.tsx"),
  ]),
] satisfies RouteConfig;

/** Treemap layout and hit testing, shared by the landing page's map and the remaining-work view. */
import type { HierarchyRectangularNode } from "d3-hierarchy";
import { hierarchy, treemap } from "d3-hierarchy";

export interface Branch<T> {
  label: string;
  children: TreeNode<T>[];
}

export interface Leaf<T> {
  size: number;
  item: T;
}

export type TreeNode<T> = Branch<T> | Leaf<T>;
export type TreemapNode<T> = HierarchyRectangularNode<TreeNode<T>>;

export function isLeaf<T>(node: TreeNode<T>): node is Leaf<T> {
  return "item" in node;
}

export interface TreemapOptions {
  /** Space kept for a heading at the top of a box, given its depth and size. */
  heading?: (depth: number, width: number, height: number) => number;
}

export function layoutTreemap<T>(
  root: Branch<T>,
  width: number,
  height: number,
  { heading }: TreemapOptions = {},
): TreemapNode<T> {
  const tree = hierarchy<TreeNode<T>>(root, (node) => (isLeaf(node) ? null : node.children))
    .sum((node) => (isLeaf(node) ? node.size : 0))
    .sort((a, b) => (b.value ?? 0) - (a.value ?? 0));
  const layout = treemap<TreeNode<T>>().size([width, height]);
  if (heading) {
    layout.paddingTop((node) => heading(node.depth, node.x1 - node.x0, node.y1 - node.y0));
  }
  return layout(tree);
}

/** The leaf at a point: down through the boxes that contain it. */
export function leafAt<T>(root: TreemapNode<T>, x: number, y: number): TreemapNode<T> | null {
  let node: TreemapNode<T> | undefined = root;
  while (node?.children) {
    node = node.children.find((c) => x >= c.x0 && x < c.x1 && y >= c.y0 && y < c.y1);
  }
  return node ?? null;
}

/** Items as a tree of the folders in their paths; the last part of a path is the item itself. */
export function folderTree<T extends { path: string; size: number }>(items: T[]): Branch<T> {
  const root: Branch<T> = { label: "", children: [] };
  const folders = new Map([["", root]]);
  const folder = (path: string): Branch<T> => {
    const known = folders.get(path);
    if (known) return known;
    const cut = path.lastIndexOf("/");
    const made: Branch<T> = { label: path.slice(cut + 1), children: [] };
    folders.set(path, made);
    folder(path.slice(0, Math.max(0, cut))).children.push(made);
    return made;
  };
  for (const item of items) {
    folder(item.path.slice(0, Math.max(0, item.path.lastIndexOf("/")))).children.push({
      size: item.size,
      item,
    });
  }
  return root;
}

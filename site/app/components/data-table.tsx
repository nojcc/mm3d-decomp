import type { ReactNode } from "react";

export interface TableColumn<T> {
  heading: string;
  cell: (row: T) => ReactNode;
  /** A column of words, set to the left; numbers are set to the right. */
  text?: boolean;
}

interface DataTableProps<T> {
  label: string;
  columns: TableColumn<T>[];
  rows: T[];
  rowKey: (row: T) => string | number;
  /** Rows set in, below the one before them. */
  indented?: (row: T) => boolean;
}

/** A table that scrolls inside its card when it is wider or longer than there is room for. */
export function DataTable<T>({ label, columns, rows, rowKey, indented }: DataTableProps<T>) {
  const side = (column: TableColumn<T>) => (column.text ? "text-left" : "text-right");
  return (
    <div
      className="max-h-[32rem] overflow-auto outline-accent focus-visible:outline-2"
      role="region"
      aria-label={label}
      tabIndex={0}
    >
      <table className="w-full text-sm tabular-nums">
        <thead className="sticky top-0 bg-surface text-muted">
          <tr>
            {columns.map((column) => (
              <th
                key={column.heading}
                className={`px-2 py-1.5 font-medium whitespace-nowrap ${side(column)}`}
              >
                {column.heading}
              </th>
            ))}
          </tr>
        </thead>
        <tbody>
          {rows.map((row) => (
            <tr key={rowKey(row)} className="border-t border-line">
              {columns.map((column, i) => (
                <td
                  key={column.heading}
                  className={`px-2 py-1.5 align-top ${side(column)} ${i === 0 ? "min-w-28" : ""} ${
                    i === 0 && indented?.(row) ? "pl-6 text-muted" : ""
                  }`}
                >
                  {column.cell(row)}
                </td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}

# Every check of the project site: building this image runs them, and it builds only if they pass.
# The pre-push hook and CI use it. Write the data first:
#
#   python3 tools/site/build.py && docker build site
FROM node:24-slim
WORKDIR /site
COPY package.json package-lock.json ./
RUN npm ci --no-fund --no-audit && npx playwright install --with-deps --only-shell chromium
COPY . .
RUN CI=1 npm run check

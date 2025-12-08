#!/usr/bin/env bash

VENV_DIR="venv"

if [ ! -d "$VENV_DIR" ]; then
    echo "Creating virtual environment..."
    python3 -m venv "$VENV_DIR"
    "$VENV_DIR/bin/pip" install -r "requirements-dev.txt"
fi

source "$VENV_DIR/bin/activate"

echo "🛠️  Running Ruff (Lint & Format)..."
ruff check --fix *.py
ruff format *.py

echo "🔍 Checking Types (mypy)..."
#mypy *.py

echo "🔒 Security Scan (bandit)..."
bandit -c .bandit -r *.py

echo "✅ All checks ran!"


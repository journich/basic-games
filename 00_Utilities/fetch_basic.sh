#!/bin/bash
#
# Fetch original BASIC source file for a game from coding-horror/basic-computer-games
#
# Usage: ./fetch_basic.sh <game_folder>
# Example: ./fetch_basic.sh 01_Acey_Ducey
#

set -e

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
GAME="$1"

if [ -z "$GAME" ]; then
    echo "Usage: $0 <game_folder>"
    echo "Example: $0 01_Acey_Ducey"
    exit 1
fi

GAME_DIR="$REPO_ROOT/$GAME"

if [ ! -d "$GAME_DIR" ]; then
    echo "Error: Game directory not found: $GAME_DIR"
    exit 1
fi

# Find the .bas file name from the original repo
echo "Fetching BASIC source for $GAME..."

# Use GitHub API to list files in the game folder
FILES=$(gh api "repos/coding-horror/basic-computer-games/contents/$GAME" --jq '.[] | select(.name | endswith(".bas")) | .name' 2>/dev/null)

if [ -z "$FILES" ]; then
    echo "Error: No .bas files found in coding-horror/basic-computer-games/$GAME"
    exit 1
fi

for BAS_FILE in $FILES; do
    echo "Downloading $BAS_FILE..."
    gh api "repos/coding-horror/basic-computer-games/contents/$GAME/$BAS_FILE" --jq '.content' | base64 -d > "$GAME_DIR/$BAS_FILE"
    echo "Saved to $GAME_DIR/$BAS_FILE"
done

echo "Done."

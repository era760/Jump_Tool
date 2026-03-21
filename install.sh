#!/bin/bash

# 3. .bashrc への追記（二重登録防止付き！）
if ! grep -q "function j()" ~/.bashrc; then
    echo "📝 Adding 'j' function to .bashrc..."
    cat << 'EOF' >> ~/.bashrc

# --- Jump_Tool configuration ---
function j() {
    local dest=$(~/bin/Jump_Tool "$1")
    if [ -n "$dest" ]; then
        cd "$dest"
    else
        echo "Error: '$1' is not registered."
    fi
}
# -------------------------------
EOF
    echo "✅ Success! Please run 'source ~/.bashrc' to start jumping."
else
    echo "⚠️ 'j' function is already in .bashrc. Skipping."
fi
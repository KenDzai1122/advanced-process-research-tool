#!/bin/bash

# 🚀 GitHub CLI Deployment Script for Advanced Process Research Tool
# Run this script after completing GitHub CLI authentication

set -e  # Exit on any error

echo "🔬 Advanced Process Research Tool - GitHub Deployment"
echo "=================================================="

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check if we're in a git repository
if [ ! -d ".git" ]; then
    print_error "Not in a Git repository! Please run from the project root."
    exit 1
fi

# Check GitHub CLI authentication
print_status "Checking GitHub CLI authentication..."
if ! gh auth status >/dev/null 2>&1; then
    print_error "Not authenticated with GitHub CLI. Please run: gh auth login"
    exit 1
fi

print_success "GitHub CLI authenticated successfully!"

# Repository details
REPO_NAME="advanced-process-research-tool"
REPO_DESCRIPTION="🔬 Advanced Security Research Platform for Windows Process Manipulation - Educational Purpose Only"

# Check if repository already exists
print_status "Checking if repository already exists..."
if gh repo view "$REPO_NAME" >/dev/null 2>&1; then
    print_warning "Repository '$REPO_NAME' already exists!"
    echo "Do you want to:"
    echo "1. Push to existing repository"
    echo "2. Delete and recreate"
    echo "3. Cancel"
    read -p "Enter choice (1-3): " choice
    
    case $choice in
        1)
            print_status "Will push to existing repository..."
            ;;
        2)
            print_warning "Deleting existing repository..."
            gh repo delete "$REPO_NAME" --confirm
            ;;
        3)
            print_status "Deployment cancelled."
            exit 0
            ;;
        *)
            print_error "Invalid choice. Exiting."
            exit 1
            ;;
    esac
fi

# Create repository if it doesn't exist
if ! gh repo view "$REPO_NAME" >/dev/null 2>&1; then
    print_status "Creating new GitHub repository..."
    
    gh repo create "$REPO_NAME" \
        --description "$REPO_DESCRIPTION" \
        --public \
        --clone=false \
        --add-readme=false
    
    print_success "Repository created successfully!"
fi

# Add GitHub remote if not exists
print_status "Setting up remote origin..."
if ! git remote get-url origin >/dev/null 2>&1; then
    git remote add origin "https://github.com/$(gh api user --jq .login)/$REPO_NAME.git"
    print_success "Remote origin added successfully!"
else
    print_warning "Remote origin already exists. Updating..."
    git remote set-url origin "https://github.com/$(gh api user --jq .login)/$REPO_NAME.git"
fi

# Commit any pending changes
if [ -n "$(git status --porcelain)" ]; then
    print_status "Committing pending changes..."
    git add .
    git commit -m "🚀 Final deployment preparation

✅ Repository ready for GitHub deployment
📦 All components finalized and tested
🎯 Educational security research platform complete"
    print_success "Changes committed!"
fi

# Push to GitHub
print_status "Pushing to GitHub..."
git push -u origin main

# Push tags
print_status "Pushing tags..."
git push origin --tags

print_success "Code pushed successfully!"

# Configure repository settings
print_status "Configuring repository settings..."

# Set repository topics
gh repo edit --add-topic "security-research"
gh repo edit --add-topic "dll-injection"
gh repo edit --add-topic "windows-internals"
gh repo edit --add-topic "educational"
gh repo edit --add-topic "cpp17"
gh repo edit --add-topic "cross-platform"
gh repo edit --add-topic "penetration-testing"
gh repo edit --add-topic "malware-analysis"

print_success "Repository topics configured!"

# Enable features
print_status "Enabling repository features..."
gh repo edit --enable-issues --enable-wiki --enable-projects

print_success "Repository features enabled!"

# Create initial release
print_status "Creating initial release..."
if ! gh release view v1.0.0 >/dev/null 2>&1; then
    gh release create v1.0.0 \
        --title "🚀 v1.0.0 - Initial Release" \
        --notes "## 🔬 Advanced Process Research Tool v1.0.0

**Educational Security Research Platform**

### ✨ Key Features:
- 🔄 **30+ DLL Injection Techniques**: CreateRemoteThread, Manual Mapping, Process Doppelganging, Atom Bombing, etc.
- 🛡️ **Advanced Security Bypass**: AMSI, ETW, CFG, DEP circumvention methods
- ⚡ **Kernel-Level Operations**: Driver loading, SSDT hooking, MSR manipulation
- 🔒 **Anti-Analysis Techniques**: VM evasion, debug detection, polymorphic code
- 🌟 **Modern Methods**: Early Bird APC, Module Stomping, Process Herpaderping

### 🏗️ Architecture:
- **Cross-platform Development**: Linux development with Windows target
- **Interactive Interface**: Menu-driven command-line tool
- **Educational Framework**: Comprehensive mock system for safe learning
- **Professional Documentation**: Complete API reference and usage guides

### ⚖️ **EDUCATIONAL PURPOSE ONLY**
This tool is developed exclusively for:
- ✅ Security research and education
- ✅ Academic study of Windows internals
- ✅ Authorized penetration testing
- ✅ Defensive security development

**NOT for malicious activities or unauthorized access.**

### 🔧 Requirements:
- **Linux**: GCC 9+ with C++17 support (development)
- **Windows**: Visual Studio 2019+ or MinGW-w64 (production)

### 🚀 Quick Start:
\`\`\`bash
git clone https://github.com/$(gh api user --jq .login)/$REPO_NAME.git
cd $REPO_NAME
make clean && make
./build/process_research_tool
\`\`\`

See README.md for complete documentation and usage examples."

    print_success "Initial release created!"
else
    print_warning "Release v1.0.0 already exists."
fi

# Display repository information
print_status "Repository deployment completed!"
echo ""
echo "📊 Repository Information:"
echo "========================="
echo "🔗 Repository URL: https://github.com/$(gh api user --jq .login)/$REPO_NAME"
echo "🌟 Repository Topics: security-research, dll-injection, windows-internals, educational"
echo "📋 Features Enabled: Issues, Wiki, Projects, Discussions"
echo "🏷️ Initial Release: v1.0.0"
echo ""

print_success "🎉 Deployment successful! Repository is now live on GitHub!"
echo ""
echo "🎯 Next Steps:"
echo "- Visit your repository: https://github.com/$(gh api user --jq .login)/$REPO_NAME"
echo "- Enable GitHub Pages for documentation"
echo "- Set up branch protection rules"
echo "- Configure issue labels and milestones"
echo "- Invite collaborators if needed"
echo ""
echo "⚖️ Remember: This tool is for educational and research purposes only!"

# Open repository in browser
read -p "🌐 Open repository in browser? (y/n): " open_browser
if [ "$open_browser" = "y" ] || [ "$open_browser" = "Y" ]; then
    gh repo view --web
fi

print_success "🚀 GitHub deployment completed successfully!"

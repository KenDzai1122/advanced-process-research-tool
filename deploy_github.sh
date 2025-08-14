#!/bin/bash

# 🚀 Advanced Process Research Tool - GitHub Upload Script
# Automated deployment to GitHub repository

echo "🔬 Advanced Process Research Tool - GitHub Deployment"
echo "======================================================"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Repository information
REPO_NAME="advanced-process-research-tool"
REPO_DESCRIPTION="🔬 Advanced Security Research Platform for Windows Process Manipulation - Educational Purpose"

echo -e "${BLUE}📋 Repository Setup Information:${NC}"
echo "Repository Name: $REPO_NAME"
echo "Description: $REPO_DESCRIPTION"
echo ""

# Check if we're in the right directory
if [ ! -f "src/main.cpp" ] || [ ! -f "README.md" ]; then
    echo -e "${RED}❌ Error: Not in the correct project directory!${NC}"
    echo "Please run this script from the project root directory."
    exit 1
fi

# Check Git status
echo -e "${BLUE}📊 Checking Git repository status...${NC}"
git status

echo ""
echo -e "${YELLOW}🎯 Manual GitHub Repository Creation Required${NC}"
echo ""
echo "Since GitHub CLI is not available, please follow these steps:"
echo ""

echo -e "${GREEN}Step 1: Create GitHub Repository${NC}"
echo "1. Go to https://github.com"
echo "2. Click the '+' button and select 'New repository'"
echo "3. Repository name: ${REPO_NAME}"
echo "4. Description: ${REPO_DESCRIPTION}"
echo "5. Set visibility: Public (recommended for educational projects)"
echo "6. DO NOT initialize with README, .gitignore, or license (we already have them)"
echo "7. Click 'Create repository'"
echo ""

echo -e "${GREEN}Step 2: Get Repository URL${NC}"
echo "After creating the repository, GitHub will show you the repository URL."
echo "It will look like: https://github.com/YOUR_USERNAME/${REPO_NAME}.git"
echo ""

read -p "Enter your GitHub username: " GITHUB_USERNAME
read -p "Press Enter when you have created the repository on GitHub..."

REPO_URL="https://github.com/${GITHUB_USERNAME}/${REPO_NAME}.git"

echo ""
echo -e "${GREEN}Step 3: Add Remote and Push${NC}"
echo "Executing deployment commands..."

# Add remote
echo -e "${BLUE}📤 Adding GitHub remote...${NC}"
if git remote | grep -q "origin"; then
    echo "Removing existing origin remote..."
    git remote remove origin
fi

git remote add origin "$REPO_URL"

if [ $? -eq 0 ]; then
    echo -e "${GREEN}✅ Remote added successfully${NC}"
else
    echo -e "${RED}❌ Failed to add remote${NC}"
    exit 1
fi

# Push main branch
echo -e "${BLUE}🚀 Pushing main branch...${NC}"
git push -u origin main

if [ $? -eq 0 ]; then
    echo -e "${GREEN}✅ Main branch pushed successfully${NC}"
else
    echo -e "${RED}❌ Failed to push main branch${NC}"
    echo "This might be due to authentication issues."
    echo "Please check your GitHub credentials and try again."
    exit 1
fi

# Push tags
echo -e "${BLUE}🏷️ Pushing tags...${NC}"
git push origin --tags

if [ $? -eq 0 ]; then
    echo -e "${GREEN}✅ Tags pushed successfully${NC}"
else
    echo -e "${YELLOW}⚠️ Failed to push tags (this is optional)${NC}"
fi

echo ""
echo -e "${GREEN}🎉 DEPLOYMENT SUCCESSFUL!${NC}"
echo "======================================"
echo ""
echo -e "${BLUE}📋 Repository Information:${NC}"
echo "Repository URL: $REPO_URL"
echo "Main branch: main"
echo "Latest tag: v1.0.0"
echo ""

echo -e "${BLUE}🔧 Next Steps:${NC}"
echo "1. Visit your repository: $REPO_URL"
echo "2. Enable GitHub Pages in repository settings"
echo "3. Configure branch protection rules"
echo "4. Set up repository topics: security-research, dll-injection, windows-internals, educational, cpp17"
echo "5. Enable Discussions and Wiki"
echo "6. Review and customize issue templates"
echo ""

echo -e "${BLUE}📊 Repository Statistics:${NC}"
echo "Files: $(git ls-files | wc -l)"
echo "Commits: $(git rev-list --count HEAD)"
echo "Size: $(du -sh . | cut -f1)"
echo ""

echo -e "${GREEN}✅ Advanced Process Research Tool successfully deployed to GitHub!${NC}"
echo -e "${YELLOW}⚖️ Remember: This tool is for educational and research purposes only.${NC}"

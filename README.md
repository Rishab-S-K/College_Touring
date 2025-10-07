# College Grand Tour

## College Touring Application

This application helps users plan and optimize tours between various colleges across the United States. The system allows users to view college information, calculate distances, plan routes, and purchase souvenirs from each visited college.

### Features

- View detailed information about colleges
- Calculate distances between colleges
- Plan optimized routes for college tours
- Browse and purchase souvenirs from colleges
- Administrative tools to manage college and souvenir data

## Getting Started

### Prerequisites

- Qt 6.8.1 or higher
- C++17 compatible compiler
- SQLite3 support

# College Grand Tour

## Installation
1. Clone the repository
   ```bash
   git clone https://github.com/yourusername/college-grand-tour.git
   ```
2. Open the project in Qt Creator
   ```
   open College_Touring_Project.pro
   ```
3. Build the project (Linux/Mac)
   ```bash
   qmake && make
   ```
4.  Build the project (Windows)
   Using Qt Creator (recommended):

   Open the project in Qt Creator
   Select your MinGW kit
   Click the Build button

   OR

   # From Qt Command Prompt (Start → Qt → Qt Command Prompt)
   cd path\to\project
   qmake
   mingw32-make
## Usage
Run the application (Linux/Mac):
```bash
./College_Touring_Project
```

Run the application (Windows):
```bash
cd path\to\project
release\College_Touring_Project.exe
```
Note: If you get "Entry Point Not Found" errors, use:
```bash
windeployqt.exe release\College_Touring_Project.exe
```

## Troubleshooting install
Windows: Entry Point Not Found Error
If you see errors related to missing entry points like _ZNKSt25__codecvt_utf8_utf16_baseIwE10do_unshiftER9_MbstatetPcS3_RS3_:

Ensure you're using the same MinGW version that Qt was built with
Run the application from Qt Creator or Qt Command Prompt
Use windeployqt.exe as described in the Running section

## User Interface
- **Main Window**: Browse colleges, plan tours, and view souvenirs
- **Admin Window**: Add, edit, or remove colleges and souvenirs (login required)

## Documentation

Complete documentation is available in the `/Docs/` folder. The documentation includes:
- Class descriptions and relationships
- Function specifications
- Database schema
- UML diagrams (using PlantUML)
- User guides

To view the documentation:
1. In the project directory open `_Documentation Home.lnk`
OR 
1. Navigate to the `/Docs/` folder
2. Open `index.html` in your web browser

## Development
The project uses the following structure:
- **College Management**: `collegeManager.cpp/.h`, `college.cpp/.h`
- **Souvenir Management**: `souvenir.cpp/.h`
- **Database Handling**: `databaseManager.cpp/.h`, sqlite
- **User Interface**: `mainWindow.cpp/.h`, `adminWindow.cpp/.h`
- **Dialogs**: `login.cpp/.h`, `addCollege.cpp/.h`, `addSouvenir.cpp/.h`

## Contributors: 
Doug Kaplan | Rishab Senthil Kumar | Thong Nguyen | Kelly Dempster
© 2025 Team Grand Tour
# Gym Tracker

An arcade-themed gym workout tracker application designed for embedded systems with VGA display, PS/2 keyboard input, and audio output capabilities.

## 🏋️ Project Overview

The Gym Tracker is an interactive fitness application that allows users to track their workouts in a gamified environment. Users can input personal information, select workouts, complete exercise sessions with customizable sets and repetitions, and view comprehensive progress summaries including BMI calculations, calorie burn tracking, and points accumulation.

## Block Diagram

![Gym Tracker System Architecture](block_diagram.jpg)

## ✨ Features

### Core Functionality
- **User Profile Management**: Store and manage personal information (name, age, height, weight)
- **Workout Selection**: Choose from a variety of exercise types
- **Exercise Tracking**: Complete workouts with customizable sets (up to 3) and reps (up to 4)
- **Progress Monitoring**: Track points, calories burned, and workout completion
- **BMI Calculation**: Automatic BMI computation and weight status assessment
- **Workout Summary**: Comprehensive end-of-session reporting

### Technical Features
- **VGA Display**: High-resolution graphics with custom UI elements
- **PS/2 Keyboard Support**: Full keyboard input for user interaction
- **Push Button Interface**: Hardware buttons for navigation and control
- **Audio Output**: Speaker support for enhanced user experience
- **Terminal Debugging**: Console output for development and testing

## 🎮 How to Operate

### Part A: User Profile Setup
1. **Start the Application**: Press `key0` to begin
2. **Enter Personal Information**: Using PS/2 keyboard, type:
   - Name (press Enter after typing)
   - Age (press Enter after typing)
   - Height (press Enter after typing)
   - Weight (press Enter after typing)
3. **Continue**: Press `key0` to proceed to workout selection

### Part B: Workout Selection
- **Navigate Workouts**: Use `WASD` keys to hover over different workout options
- **Select Workout**: Press `Enter` to choose the highlighted workout
- **Return to Selection**: After completing a workout, you'll return here to choose the next one

### Part C: Workout Execution
1. **Add Repetitions**: Press `key2` to increment reps (maximum: 4)
2. **Add Sets**: Press `key1` to increment sets (maximum: 3)
3. **Complete Workout**: Press `key3` to finish the current workout
4. **Continue or End**: 
   - Press `key0` if this is your last workout (leads to summary page)
   - Otherwise, return to Part B for next workout selection

### Workout Summary
- **Personal Information**: Review entered details
- **BMI Calculation**: View calculated Body Mass Index
- **Weight Status**: See BMI-based weight classification
- **Points Earned**: Total points accumulated during the session
- **Calories Burned**: Total calories expended during workouts
- **Session End**: Workout day completion

## 🔌 Hardware Requirements

### Input Devices
- **PS/2 Keyboard**: For text input and navigation
- **Push Buttons**: 
  - `key0`: Start/Continue/End session
  - `key1`: Increment sets
  - `key2`: Increment reps
  - `key3`: Complete workout

### Output Devices
- **VGA Display**: High-resolution graphics output
- **Speakers**: Audio feedback and notifications
- **Terminal**: Debug output and testing interface

### System Requirements
- VGA-compatible display system
- PS/2 keyboard interface
- Push button hardware
- Audio output capabilities
- Memory-mapped I/O support

## 🏗️ System Architecture

### Input Processing
- **PS/2 Protocol**: Keyboard input handling and parsing
- **Button Interface**: Hardware button state monitoring
- **Input Validation**: Data verification and error handling

### Display System
- **VGA Controller**: Custom graphics rendering
- **UI Framework**: Arcade-themed user interface
- **Real-time Updates**: Dynamic display refresh

### Data Management
- **User Profiles**: Personal information storage
- **Workout Tracking**: Exercise session monitoring
- **Progress Calculation**: BMI, calories, and points computation

## 📊 Data Structures

### User Profile
```c
typedef struct {
    char name[MAX_INPUT_LENGTH];
    char age[MAX_INPUT_LENGTH];
    char height[MAX_INPUT_LENGTH];
    char weight[MAX_INPUT_LENGTH];
} UserProfile;
```

### Workout Session
```c
typedef struct {
    int current_sets;
    int current_reps;
    int total_workouts;
    int total_points;
    float total_calories;
} WorkoutSession;
```

### Exercise Database
```c
typedef struct {
    char name[MAX_INPUT_LENGTH];
    char description[MAX_INPUT_LENGTH];
    int duration;
    float calories_per_body_weight_per_rep;
} Workout;
```

## 🚀 Getting Started

### Prerequisites
- C compiler (GCC recommended)
- Hardware system with VGA display support
- PS/2 keyboard interface
- Push button hardware
- Audio output capabilities

### Compilation
```bash
gcc -o gym-tracker main.c -lm
```

### Running
```bash
./gym-tracker
```

## 🎯 Workout Flow

```
Start → Profile Setup → Workout Selection → Workout Execution → 
Continue/End → Summary Page → End Session
```

### Navigation Controls
- **WASD Keys**: Navigate workout options
- **Enter**: Select highlighted workout
- **Key0**: Start/Continue/End session
- **Key1**: Increment sets
- **Key2**: Increment reps
- **Key3**: Complete workout

## 📈 Progress Tracking

### Metrics Calculated
- **BMI**: Body Mass Index based on height and weight
- **Weight Status**: BMI classification (Underweight, Normal, Overweight, Obese)
- **Points System**: Gamification rewards for workout completion
- **Calorie Burn**: Energy expenditure calculations
- **Workout Count**: Total exercises completed

### Data Persistence
- Session-based data storage
- Real-time progress updates
- End-of-session comprehensive reporting

## 🛠️ Development Features

### Debug Support
- **Terminal Output**: Console logging for development
- **Input Validation**: Error checking and user feedback
- **State Monitoring**: Application state tracking

### Performance Optimization
- **Efficient Rendering**: Optimized VGA display updates
- **Memory Management**: Efficient data structure usage
- **Real-time Response**: Minimal input lag

## 🔍 Troubleshooting

### Common Issues
1. **Display Problems**: Check VGA connections and hardware compatibility
2. **Keyboard Issues**: Verify PS/2 device compatibility and connections
3. **Button Problems**: Ensure push button hardware is properly connected
4. **Audio Issues**: Check speaker connections and audio hardware support

### Debug Information
- Terminal output for application state
- Input validation feedback
- Error logging and status messages

## 📚 Technical Specifications

### Display System
- **Resolution**: VGA compatible
- **Color Depth**: 16-bit color support
- **Refresh Rate**: Real-time updates
- **UI Theme**: Arcade-style graphics

### Input Processing
- **PS/2 Protocol**: Standard keyboard interface
- **Button Sampling**: Hardware button monitoring
- **Input Buffering**: Efficient input handling

### Audio System
- **Sample Rate**: Audio output support
- **Sound Effects**: User feedback notifications
- **Volume Control**: Adjustable audio levels

## 🤝 Contributing

### Development Guidelines
1. Follow C programming standards
2. Maintain hardware compatibility
3. Add comprehensive error handling
4. Include debug output for new features
5. Test on target hardware platform

### Code Structure
- Modular function design
- Clear variable naming conventions
- Comprehensive commenting
- Error handling patterns

## 📄 License

This project is provided as-is for educational and development purposes. Please ensure compliance with your hardware platform's licensing requirements.

## 🙏 Acknowledgments

- Hardware abstraction layer design
- Custom graphics rendering system
- Embedded systems optimization
- Real-time application development
- Arcade-style UI design

## 📞 Support

For technical support or development questions:
- Review hardware compatibility requirements
- Check system memory and I/O capabilities
- Verify compiler and toolchain setup
- Consult embedded systems documentation
- Use terminal debug output for troubleshooting

---

**Note**: This application is designed for specific hardware platforms with VGA display, PS/2 keyboard, and push button support. Ensure your system meets all minimum requirements before attempting to compile and run the application.

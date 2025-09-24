# Overview

This repository contains the CE Development (CEdev) framework, which is a comprehensive development environment for the TI-84 Plus CE graphing calculator. The project provides examples, templates, and demonstrations of various programming capabilities for the CE platform, including standalone C/C++ programs, library integrations, and system utilities. The framework supports graphics programming, file I/O, USB communication, mathematical operations, and hardware-specific features like LCD control and real-time clock functionality.

## Recent Projects

**Metronome Application** (September 2025): Created a visual metronome program for TI-84 Plus CE in C. Features include:
- Visual beat indicator with animated circles
- Adjustable BPM from 40-200 (5 BPM increments)  
- Start/stop controls
- Real-time BPM adjustment
- Clean user interface with instructions
- Builds to METRONME.8xp (9KB) ready for calculator transfer

# User Preferences

Preferred communication style: Simple, everyday language.

# System Architecture

## Development Framework Structure
The CEdev framework follows a modular architecture with clear separation between standalone examples and library-dependent examples. The main architectural components include:

**Example Organization**: The codebase is organized into two primary categories - standalone examples that demonstrate core calculator functionality, and library examples that showcase integration with external libraries like GraphX, FileIOC, and USB drivers.

**Build System**: Each example includes automated testing capabilities through JSON-based test configurations that define key sequences, expected screen outputs, and validation checksums for quality assurance.

**Hardware Abstraction**: The framework provides direct access to calculator hardware features including LCD control, keyboard input, real-time clock, and memory management while maintaining portability across the CE platform.

## Graphics and Display Architecture
The graphics system uses a palette-based rendering approach with support for sprites, tilemaps, and direct pixel manipulation:

**Rendering Pipeline**: Graphics operations use a double-buffered system where drawing occurs on a hidden buffer before being displayed, enabling smooth animations and complex visual effects.

**Asset Management**: Images and graphics assets can be embedded directly in programs or stored in external AppVar files for modular content distribution.

**Text Rendering**: Multiple text rendering systems are supported, including custom fonts, scaled text, and clipped text rendering for different display scenarios.

## File and Data Management
The file system architecture supports multiple storage backends and data formats:

**Variable System**: Integration with the calculator's native variable system allows programs to read and write to calculator memory using familiar variable names and types.

**External Storage**: Support for USB mass storage devices and FAT file systems enables large file operations and data exchange with external systems.

**Compression**: Built-in compression capabilities for sprites, tilemaps, and other assets to optimize storage usage in the calculator's limited memory.

## Input and Control Systems
The input architecture provides comprehensive keyboard and control management:

**Keypad Interface**: Low-level keyboard scanning with support for both single key detection and simultaneous multi-key input for complex control schemes.

**Event Handling**: Timer-based input polling and event-driven programming models for responsive user interfaces.

# External Dependencies

## Core Libraries
- **GraphX**: Primary graphics library providing sprite rendering, shape drawing, palette management, and advanced graphics operations
- **FileIOC**: File input/output library for calculator variable manipulation and external file system access
- **FontLibC**: Text rendering library supporting custom fonts and advanced typography features
- **KeypadC**: Keyboard input handling library for single and multi-key detection

## Hardware Drivers
- **USBDrvCE**: USB communication driver enabling connection to external devices and mass storage
- **MSDDrvCE**: Mass storage device driver for USB storage device access
- **FATDrvCE**: FAT file system driver for reading and writing files on external storage devices

## System Integration
- **TI-OS APIs**: Direct integration with calculator operating system functions for mathematical operations, program execution, and system resource management
- **Real-Time Clock**: Hardware timer and clock functionality for time-based operations and precise timing control
- **Memory Management**: Low-level memory access and management for optimal performance in the calculator's constrained environment

## Development Tools
- **Automated Testing Framework**: JSON-based test configuration system for validating program behavior and output
- **Asset Conversion Tools**: Utilities for converting images, fonts, and other assets into calculator-compatible formats
- **Build System**: Makefile-based compilation system supporting both C and C++ development with automatic dependency management
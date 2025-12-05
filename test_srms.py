#!/usr/bin/env python3
"""
Test script for Student Management System (SRMS)
Automates login and test cases
"""

import subprocess
import time
import sys

def run_srms_with_input(inputs):
    """Run SRMS with automated inputs"""
    try:
        process = subprocess.Popen(
            ['srms.exe'],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            cwd=r'C:\codes\srms ccc project'
        )
        
        stdout, stderr = process.communicate(input=inputs, timeout=30)
        return stdout, stderr, process.returncode
    except subprocess.TimeoutExpired:
        process.kill()
        return "", "Process timeout", -1
    except Exception as e:
        return "", str(e), -1

print("=" * 80)
print("STUDENT MANAGEMENT SYSTEM - AUTOMATED TEST SUITE")
print("=" * 80)

# Test Case 1: Login with ADMIN credentials
print("\n[TEST 1] LOGIN WITH ADMIN CREDENTIALS")
print("-" * 80)
inputs = "admin\nadmin123\n11\n"  # admin login, then logout
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: admin / admin123")
print("Action: Attempt login")
if "Login Successful" in stdout or "Welcome" in stdout:
    print("✓ PASS: Admin login successful")
else:
    print("✗ FAIL: Admin login failed")
print("\nOutput snippet:")
print(stdout[:500] if stdout else "No output")

# Test Case 2: Login with USER credentials
print("\n[TEST 2] LOGIN WITH USER CREDENTIALS")
print("-" * 80)
inputs = "user\nuser123\n4\n"  # user login, then logout
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: user / user123")
print("Action: Attempt login")
if "Login Successful" in stdout or "Welcome" in stdout:
    print("✓ PASS: User login successful")
else:
    print("✗ FAIL: User login failed")

# Test Case 3: Login with STAFF credentials
print("\n[TEST 3] LOGIN WITH STAFF CREDENTIALS")
print("-" * 80)
inputs = "staff\nstaff123\n6\n"  # staff login, then logout
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: staff / staff123")
print("Action: Attempt login")
if "Login Successful" in stdout or "Welcome" in stdout:
    print("✓ PASS: Staff login successful")
else:
    print("✗ FAIL: Staff login failed")

# Test Case 4: Login with GUEST credentials
print("\n[TEST 4] LOGIN WITH GUEST CREDENTIALS")
print("-" * 80)
inputs = "guest\nguest123\n"  # guest login
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: guest / guest123")
print("Action: Attempt login")
if "Login Successful" in stdout or "Welcome" in stdout:
    print("✓ PASS: Guest login successful")
else:
    print("✗ FAIL: Guest login failed")

# Test Case 5: Invalid credentials
print("\n[TEST 5] LOGIN WITH INVALID CREDENTIALS")
print("-" * 80)
inputs = "invalid\npassword123\n"
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: invalid / password123")
print("Action: Attempt login with wrong credentials")
if "Invalid username or password" in stdout:
    print("✓ PASS: Correctly rejected invalid credentials")
else:
    print("✗ FAIL: Should have rejected invalid credentials")

# Test Case 6: Add Student (ADMIN only)
print("\n[TEST 6] ADD STUDENT RECORD")
print("-" * 80)
inputs = "admin\nadmin123\n1\n101\nJohnDoe\n85\n90\n88\n11\n"
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: Admin login, Add Student (Roll: 101, Name: JohnDoe, Marks: 85, 90, 88)")
if "Student Added Successfully" in stdout:
    print("✓ PASS: Student added successfully")
else:
    print("✗ FAIL: Failed to add student")

# Test Case 7: Display Students
print("\n[TEST 7] DISPLAY STUDENTS")
print("-" * 80)
inputs = "admin\nadmin123\n2\n11\n"
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: Admin login, Display Students")
if "Roll" in stdout and "Name" in stdout:
    print("✓ PASS: Students displayed")
else:
    print("✗ FAIL: Failed to display students")

# Test Case 8: Search Student
print("\n[TEST 8] SEARCH STUDENT")
print("-" * 80)
inputs = "admin\nadmin123\n3\n101\n11\n"
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: Admin login, Search Student (Roll: 101)")
if "Record Found" in stdout or "101" in stdout:
    print("✓ PASS: Student found")
else:
    print("✗ FAIL: Failed to find student")

# Test Case 9: View Report Card
print("\n[TEST 9] VIEW REPORT CARD")
print("-" * 80)
inputs = "user\nuser123\n3\n101\n4\n"
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: User login, View Report Card (Roll: 101)")
if "REPORT CARD" in stdout or "Percentage" in stdout:
    print("✓ PASS: Report card displayed")
else:
    print("✗ FAIL: Failed to display report card")

# Test Case 10: Class Analytics
print("\n[TEST 10] CLASS ANALYTICS")
print("-" * 80)
inputs = "staff\nstaff123\n5\n6\n"
stdout, stderr, code = run_srms_with_input(inputs)
print("Input: Staff login, View Class Analytics")
if "Analytics" in stdout or "Average" in stdout:
    print("✓ PASS: Analytics displayed")
else:
    print("✗ FAIL: Failed to display analytics")

print("\n" + "=" * 80)
print("TEST SUITE COMPLETED")
print("=" * 80)

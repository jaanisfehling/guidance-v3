#!/usr/bin/env python3
import sqlite3
import json
import sys
import os
from datetime import datetime

def read_navigation_db(db_path=None):
    """
    Read all states from the navigation database
    
    Args:
        db_path (str): Path to SQLite database. If None, looks for most recent .sqlite3 file
    """
    # If no path provided, find most recent navigation database
    if db_path is None:
        current_dir = os.getcwd()
        sqlite_files = [f for f in os.listdir(current_dir) if f.startswith('navigation') and f.endswith('.sqlite3')]
        if not sqlite_files:
            print("No navigation database files found in current directory")
            return
        db_path = max(sqlite_files)  # Most recent file
        print(f"Using database: {db_path}")

    try:
        # Connect to database
        conn = sqlite3.connect(db_path)
        cursor = conn.cursor()
        
        # Get all records
        cursor.execute("SELECT id, timestamp, data FROM state ORDER BY id")
        rows = cursor.fetchall()
        
        if not rows:
            print("No records found in database")
            return
        
        # Print records
        print(f"\nFound {len(rows)} records:")
        print("-" * 80)
        for row in rows:
            id, timestamp, data = row
            try:
                # Parse JSON data
                state_data = json.loads(data)
                print(f"ID: {id}")
                print(f"Timestamp: {timestamp}")
                print("State Data:")
                print(json.dumps(state_data, indent=2))
                print("-" * 80)
            except json.JSONDecodeError:
                print(f"Error parsing JSON for record {id}")
                
    except sqlite3.Error as e:
        print(f"SQLite error: {e}")
    except Exception as e:
        print(f"Error: {e}")
    finally:
        if 'conn' in locals():
            conn.close()

if __name__ == "__main__":
    if len(sys.argv) > 1:
        read_navigation_db(sys.argv[1])
    else:
        read_navigation_db()
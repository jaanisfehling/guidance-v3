#!/usr/bin/env python3
import sqlite3
import json
import sys
import os
import csv
from datetime import datetime

def export_to_csv(db_path=None):
    """
    Export all states from the navigation database to CSV
    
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
            
        # Create output filename based on input database name
        output_file = os.path.splitext(db_path)[0] + '.csv'
        
        # Get headers from first row's JSON data
        first_json = json.loads(rows[0][2])
        json_headers = list(first_json.keys())
        headers = ['id', 'timestamp'] + json_headers
        
        # Write to CSV
        with open(output_file, 'w', newline='') as csvfile:
            writer = csv.DictWriter(csvfile, fieldnames=headers)
            writer.writeheader()
            
            for row in rows:
                id, timestamp, data = row
                try:
                    # Parse JSON data
                    state_data = json.loads(data)
                    # Combine all data into one row
                    row_data = {
                        'id': id,
                        'timestamp': timestamp,
                        **state_data  # Unpack the JSON data
                    }
                    writer.writerow(row_data)
                except json.JSONDecodeError:
                    print(f"Error parsing JSON for record {id}")
                    continue
        
        print(f"\nExported {len(rows)} records to {output_file}")
        print(f"Columns: {', '.join(headers)}")
        
    except sqlite3.Error as e:
        print(f"SQLite error: {e}")
    except Exception as e:
        print(f"Error: {e}")
    finally:
        if 'conn' in locals():
            conn.close()

if __name__ == "__main__":
    if len(sys.argv) > 1:
        export_to_csv(sys.argv[1])
    else:
        export_to_csv()
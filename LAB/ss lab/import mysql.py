import mysql.connector

try:
    db = mysql.connector.connect(
        host="localhost",
        user="root",
        password="nigganigga47"
    )
    print("✅ MySQL connection successful!")
except mysql.connector.Error as err:
    print(f"❌ Error: {err}")

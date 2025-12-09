📒 Address Book Management System (C)

A menu-driven contact management application written in C. It allows users to add, view, search, edit, delete, and save contacts in a digital phonebook. All data is stored in a CSV file, ensuring permanent storage even after the program closes.

📌 Features

Add new contacts with validation

View all saved contacts in a formatted table

Search contacts by name, mobile, or email

Edit or update existing contact details

Delete contacts with confirmation

Automatically save all data to contacts.csv

🧠 How It Works

On startup, the program checks if contacts.csv exists.

If available, contacts are loaded into memory; otherwise, a new file is created.

Each contact contains Name, Mobile Number, Email ID.

Strict validation ensures:

Name contains only alphabets/spaces

Mobile number is 10 digits and starts with 6/7/8/9

Email must be valid and unique

After every update, the file is rewritten to keep data persistent.

📁 File Format

contacts.csv stores:

<total_contacts>
name,mobile,email
name,mobile,email

🚀 Technologies Used

C language

File handling (CSV)

Strings & validation

Arrays and structures

▶️ Compilation
gcc main.c -o addressbook
./addressbook

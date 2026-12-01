# Inventory & Product Search System

A menu-driven C language project that manages store/warehouse inventory using **Linked Lists**, **Binary Search Trees (BST)**, **Searching**, and **Sorting** with real-time stock status (`In Stock` / `Out of Stock`).

## Data Structures & Algorithms Used
- **Linked List:** Stores product records dynamically (`id`, `name`, `price`, `qty`, `next`) so items can be added and traversed easily.
- **Binary Search Tree (BST):** Indexes products by **Product ID** for fast ID-based lookup and displays items sorted by ID using in-order traversal.
- **Searching:**
  - **BST Search:** Searches products quickly by Product ID.
  - **Linear Substring Search:** Searches products by name (case-insensitive) and shows stock availability.
- **Sorting:** Sorts products by **Price** (low to high) to help compare item costs.

## Features
1. **Add Product:** Add a new item (`ID Name Price Stock`) or increase stock if the ID already exists.
2. **Search by ID:** Look up a product using its Product ID.
3. **Search by Name:** Find matching products by name or keyword.
4. **Show by ID:** Display all products sorted by ID via BST in-order traversal.
5. **Sort by Price:** View products arranged from lowest to highest price.
6. **Update Stock:** Update item stock quantity (`0` marks the item as **Out of Stock**).

## How to Compile and Run
'''bash
gcc main.c -o main.exe
./main.exe
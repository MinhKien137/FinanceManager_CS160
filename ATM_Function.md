## **Input Safety Gates**   
1. **Type Guard** **:** Read money as long long. Clear std::cin buffer on invalid text input to prevent crashes.  
2. **Date Guard**: Validate YYYY MM DD using the existing DATE::NumDay(month, year).  
3. **Balance Guard:** Check current balance before allowing any withdrawal.  
   
- **Step 1: Session Init (wallet indentification)**  
  - Input wallet name —> hash via HASH into activeKey. Keep activeKey active for the whole session.  
- **Step 2: Menu Actions (Using activeKey)**  
1. **Balance Inquiry:** Query BST_KEY using activeKey (via a new wrapper if needed)   
 —> print balance and last date.  
2. **Deposit:** Input amount > 0 + valid date —> pack into Object (+amount) —> insert into BST_KEY —> push to DEQUE.  
3. **Withdraw:** Input amount > 0 + valid date —> verify balance >= amount —> pack into Object (-amount)—> insert into BST_KEY —> push to DEQUE.  
4. **History view:** Traverse the existing DEQUE and print recent transactions.  
5. **Get Range Stats:** Input valid startDate and endDate —> call GetRange on BST_KEY with activeKey —> print total fluctuation.  
6. **Recurring Transaction Management**  
7. **Switch / Exit:** Clear activeKey to return to Step 1, or exit loop.  
   
   

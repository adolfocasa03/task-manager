# UC04 — Aggiungere un'attività a un gruppo

- **Attore:** Utente
- **Precondizioni:** È presente un gruppo con meno di dieci attività.
- **Sequenza principale:**
  1. L'utente seleziona il pulsante “+” nel gruppo.
  2. L'applicazione aggiunge una nuova attività con titolo iniziale “New Task” e descrizione iniziale “Task Description”.
  3. L'applicazione aggiorna il contatore delle attività del gruppo.
- **Sequenze alternative:**
  - Se il gruppo contiene già dieci attività, la selezione del pulsante “+” non ne aggiunge altre.
- **Postcondizioni:** La nuova attività è visibile nel gruppo e conteggiata nel limite di dieci.

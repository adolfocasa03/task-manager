# UC06 — Contrassegnare un'attività come completata

- **Attore:** Utente
- **Precondizioni:** È presente un'attività in un gruppo.
- **Sequenza principale:**
  1. L'utente seleziona la casella di controllo dell'attività.
  2. La casella mostra lo stato selezionato.
- **Sequenze alternative:**
  - Se la casella è già selezionata, l'utente può deselezionarla per rimuovere il contrassegno.
- **Postcondizioni:** Lo stato della casella resta visibile sull'attività nella sessione corrente. L'applicazione non applica altre azioni o filtri in base a tale stato.

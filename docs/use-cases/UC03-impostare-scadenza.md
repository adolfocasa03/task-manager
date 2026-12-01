# UC03 — Impostare la scadenza di un gruppo

- **Attore:** Utente
- **Precondizioni:** È presente un gruppo nell'area di lavoro.
- **Sequenza principale:**
  1. L'utente apre il menu del gruppo e seleziona “Edit Date”.
  2. L'applicazione apre un calendario con una data selezionata.
  3. L'utente seleziona la data desiderata e preme “Edit”.
  4. L'applicazione aggiorna la scadenza del gruppo, visualizzando giorno e mese.
- **Sequenze alternative:**
  - Se l'utente chiude il calendario senza confermare, la scadenza già visualizzata non cambia.
- **Postcondizioni:** La scadenza selezionata è visualizzata nel gruppo fino alla chiusura dell'applicazione o a una successiva modifica.

package contact;

import static org.junit.jupiter.api.Assertions.*;
import org.junit.jupiter.api.Test;

class ContactEnhancementTest {
    private Contact sample(String id, String first, String last, String phone) {
        return new Contact(id, first, last, phone, "123 Main St");
    }

    @Test void rejectsBlankRequiredFields() {
        assertThrows(IllegalArgumentException.class, () -> sample(" ", "Jane", "Doe", "1234567890"));
        assertThrows(IllegalArgumentException.class, () -> sample("1", " ", "Doe", "1234567890"));
        assertThrows(IllegalArgumentException.class, () -> sample("1", "Jane", " ", "1234567890"));
        assertThrows(IllegalArgumentException.class, () -> new Contact("1", "Jane", "Doe", "1234567890", " "));
    }

    @Test void searchesNamesCaseInsensitivelyAndReturnsSortedMatches() {
        ContactService service = new ContactService();
        service.addContact(sample("2", "Jane", "Zed", "1234567890"));
        service.addContact(sample("1", "Janet", "Able", "5555555555"));
        assertEquals(2, service.searchByName("JAN").size());
        assertEquals("1", service.searchByName("jan").get(0).getContactId());
        assertEquals(0, service.searchByName("missing").size());
    }

    @Test void searchesPhoneAndRejectsBlankSearch() {
        ContactService service = new ContactService();
        service.addContact(sample("1", "Jane", "Doe", "1234567890"));
        assertEquals(1, service.searchByPhone("456").size());
        assertThrows(IllegalArgumentException.class, () -> service.searchByPhone(" "));
        assertThrows(IllegalArgumentException.class, () -> service.searchByName(null));
    }

    @Test void duplicateAndMissingContactsAreHandled() {
        ContactService service = new ContactService();
        service.addContact(sample("1", "Jane", "Doe", "1234567890"));
        assertThrows(IllegalArgumentException.class, () -> service.addContact(sample("1", "John", "Doe", "1234567890")));
        assertThrows(IllegalArgumentException.class, () -> service.deleteContact("unknown"));
        assertThrows(IllegalArgumentException.class, () -> service.updatePhone("unknown", "1234567890"));
    }
}

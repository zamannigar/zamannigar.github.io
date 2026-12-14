package contact;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Locale;

/** Validates operations and delegates persistence to a repository. */
public class ContactService {
    private final ContactRepository repository;

    public ContactService() { this(new ContactRepository()); }

    public ContactService(ContactRepository repository) {
        if (repository == null) throw new IllegalArgumentException("Repository cannot be null");
        this.repository = repository;
    }

    public void addContact(Contact contact) {
        if (contact == null) throw new IllegalArgumentException("Contact cannot be null");
        repository.save(contact);
    }

    public void deleteContact(String id) {
        if (!repository.remove(id)) throw new IllegalArgumentException("Contact ID not found");
    }

    public Contact getContact(String id) { return repository.findById(id); }

    private Contact requireContact(String id) {
        Contact contact = getContact(id);
        if (contact == null) throw new IllegalArgumentException("Contact ID not found");
        return contact;
    }

    public void updateFirstName(String id, String value) { requireContact(id).setFirstName(value); }
    public void updateLastName(String id, String value) { requireContact(id).setLastName(value); }
    public void updatePhone(String id, String value) { requireContact(id).setPhone(value); }
    public void updateAddress(String id, String value) { requireContact(id).setAddress(value); }

    /** Case-insensitive partial name search; sorted for predictable output. */
    public List<Contact> searchByName(String query) {
        String needle = normalizedQuery(query);
        List<Contact> matches = new ArrayList<>();
        for (Contact contact : repository.findAll()) {
            String fullName = (contact.getFirstName() + " " + contact.getLastName()).toLowerCase(Locale.ROOT);
            if (fullName.contains(needle)) matches.add(contact);
        }
        matches.sort(Comparator.comparing(Contact::getLastName)
                .thenComparing(Contact::getFirstName).thenComparing(Contact::getContactId));
        return List.copyOf(matches);
    }

    public List<Contact> searchByPhone(String query) {
        String needle = normalizedQuery(query);
        List<Contact> matches = new ArrayList<>();
        for (Contact contact : repository.findAll()) {
            if (contact.getPhone().contains(needle)) matches.add(contact);
        }
        matches.sort(Comparator.comparing(Contact::getContactId));
        return List.copyOf(matches);
    }

    private String normalizedQuery(String query) {
        if (query == null || query.isBlank()) throw new IllegalArgumentException("Search query cannot be blank");
        return query.strip().toLowerCase(Locale.ROOT);
    }
}

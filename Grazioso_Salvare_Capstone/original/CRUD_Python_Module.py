# Example Python Code to Insert a Document 

from pymongo import MongoClient 

class AnimalShelter(object):
    """ CRUD operations for Animal collection in MongoDB """

    def __init__(self, username, password):
        # Connection Variables
        HOST = 'localhost'
        PORT = 27017
        DB = 'aac'
        COL = 'animals'

        # Initialize Connection
        self.client = MongoClient(
            host=HOST,
            port=PORT,
            username=username,
            password=password,
            authSource='admin'
        )

        self.database = self.client[DB]
        self.collection = self.database[COL]

    # Complete this create method to implement the C in CRUD.
    def create(self, data):
        """ Insert a document into the animals collection """
        if data is not None:
            try:
                self.database.animals.insert_one(data)
                return True
            except Exception as e:
                print("Error inserting document:", e)
                return False
        else:
            raise Exception("Nothing to save, because data parameter is empty")

    # Create method to implement the R in CRUD.
    def read(self, query):
        """ Return documents that match the supplied query """
        if query is not None:
            try:
                result = self.database.animals.find(query)
                return list(result)
            except Exception as e:
                print("Error reading documents:", e)
                return []
        else:
            return [] 
    def update(self, query, update_data):
        """ Update documents that match the supplied query. """
        if query is not None and update_data is not None:
            try:
                result = self.collection.update_many(
                    query,
                    {"$set": update_data}
                )
                return result.modified_count
            except Exception as e:
                print("Error updating documents:", e)
                return 0
        else:
            return 0

    def delete(self, query):
        """Delete documents that match the supplied query."""
        if query is not None:
            try:
                result = self.collection.delete_many(query)
                return result.deleted_count
            except Exception as e:
                print("Error deleting documents:", e)
                return 0
        else:
            return 0
   
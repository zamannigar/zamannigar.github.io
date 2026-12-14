const animals = db.getSiblingDB("aac").animals;

const queries = {
    "Water Rescue": {
        animal_type: "Dog",
        breed: {
            $in: [
                "Labrador Retriever Mix",
                "Chesapeake Bay Retriever Mix",
                "Newfoundland Mix"
            ]
        },
        sex_upon_outcome: "Intact Female",
        age_upon_outcome_in_weeks: {
            $gte: 26, $lte: 156
        }
    },

    "Mountain Rescue": {
        animal_type: "Dog",
        breed: {
            $regex: "German Shepherd|Alaskan Malamute|Old English Sheepdog|Siberian Husky|Rottweiler",
            $options: "i"
        },
        sex_upon_outcome: "Intact Male",
        age_upon_outcome_in_weeks: {
            $gte: 26, $lte: 156
        }
    },

    "Disaster Rescue": {
        animal_type: "Dog",
        breed: {
            $regex: "Doberman Pinscher|German Shepherd|Golden Retriever|Bloodhound|Rottweiler",
            $options: "i"
        },
        sex_upon_outcome: "Intact Male",
        age_upon_outcome_in_weeks: {
            $gte: 20, $lte: 300
        }
    }
};

function benchmark(label) {
    print("\n========== " + label + " ==========");

    for (const [name, query] of Object.entries(queries)) {
        const times = [];
        let stats;

        for (let i = 0; i < 10; i++) {
            stats = animals.find(query)
                .explain("executionStats")
                .executionStats;

            times.push(stats.executionTimeMillis);
        }

        const average = times.reduce(
            (a, b) => a + b, 0
        ) / times.length;

        printjson({
            rescueType: name,
            recordsReturned: stats.nReturned,
            documentsExamined: stats.totalDocsExamined,
            indexKeysExamined: stats.totalKeysExamined,
            averageExecutionTimeMs: average
        });
    }
}

if (animals.getIndexes().some(
    index => index.name === "rescue_filter_idx"
)) {
    throw new Error(
        "Enhancement index already exists. Baseline cannot be measured."
    );
}

print("Total records: " + animals.countDocuments({}));

print("\nOriginal indexes:");
printjson(animals.getIndexes());

benchmark("BEFORE ENHANCEMENT");

animals.createIndex(
    {
        animal_type: 1,
        sex_upon_outcome: 1,
        age_upon_outcome_in_weeks: 1,
        breed: 1
    },
    {
        name: "rescue_filter_idx"
    }
);

benchmark("AFTER ENHANCEMENT");

print("\nUpdated indexes:");
printjson(animals.getIndexes());

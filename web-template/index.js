function format_stats(stats_json) {
    return JSON.stringify(stats_json);
}

function show_stats(stats_json) {
    let formatted_stat = format_stats(stats_json);
    formatted_stat = formatted_stat.replace(/{|}|/g, '').split(",");
    formatted_stat[0] = formatted_stat[0].split(":")[1] + ":" + formatted_stat[0].split(":")[2];
    let caseToDuplicate = document.getElementById('caseToDuplicate');
    for (let i = 0; i < formatted_stat.length; i++) {
        let clone = caseToDuplicate.cloneNode(true);
        clone.id = "dataCase" + i;
        document.getElementById('body').appendChild(clone);
        formatted_stat[i] = formatted_stat[i].replace(/"|,/g, '');
        formatted_stat[i] = formatted_stat[i].split(":")[0].toUpperCase() + ":" + formatted_stat[i].split(":")[1];
        clone.innerHTML = formatted_stat[i].replace(":", "<br>");
        clone.style.display = "flex";
    }
}

async function load_stats() {
    const file = await fetch("data/stats.json", {cache: "no-store"});
    const json = await file.json();
    show_stats(json);
}

document.addEventListener("DOMContentLoaded", load_stats)
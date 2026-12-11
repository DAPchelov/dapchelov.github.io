import docService from "../service/doc-service.js";

var foundedDocs = [];

const CreatePages = (docs) => {
    docs.map((doc) => {

    })
}

const WsDocController = (socket) => {
    socket.on('PostDoc', (data) => {
        const newDoc = data.newDoc;
        const creatorId = data.creatorId;
        newDoc && docService.postNewDoc(creatorId, newDoc).then((addedDoc) => {
            socket.emit('DocAdded', addedDoc);
        });
    });

    socket.on('EditDoc', (data) => {
        const newDoc = data.newDoc;
        newDoc && docService.editDoc(newDoc).then((edittedDoc) => {
            socket.emit('DocEditted', edittedDoc);
        });
    });

    socket.on('GetEditableDoc', (data) => {
        const docId = data.docId;
        docId && docService.getDoc(docId).then((doc) => {
            socket.emit('TakeEditableDoc', doc);
        });
    });

    socket.on('DeleteDoc', (data) => {
        const docDecNum = data.docDecNum;
        docDecNum && docService.deleteDoc(docDecNum).then((docDecNum) => {
            socket.emit('TakeDeletedDocDecNum', docDecNum);
        });
    });

    // socket.on('SearchDocs', (data) => {
    //     const searchType = data.searchType;
    //     const searchPromt = data.searchPromt;
    //     searchType && docService.searchDocs(searchType, searchPromt).then((docs) => {
    //         socket.emit('TakeFoundedDocs', docs);
    //     });
    // });

    socket.on('SearchDocs', (data) => { // Находим запрашиваемые документы и возвращаем количество найденных
        foundedDocs.length = 0;

        const searchType = data.searchType;
        const searchPromt = data.searchPromt;
        searchType && docService.searchDocs(searchType, searchPromt).then((docs) => {
            foundedDocs = docs;
            socket.emit('TakeDocsQuantity', docs.length);
        });
    });

    socket.on('GetDocsPage', (data) => { // Получаем стартовый и конечный номер документов для выдачи
        const startNum = data.startNum;
        const endNum = data.endNum;

        if ((foundedDocs.length - 1) < endNum) { // Если количество найденных документов меньше максимально запрашиваемого, то отдаём всё что есть
            endNum = foundedDocs.length - 1;
        }

        const page = foundedDocs.slice(startNum, endNum);

        socket.emit('TakeDocsPage', page);
    });
}

export default WsDocController;